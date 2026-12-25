/* Copyright 2017 Martin Knappe (martin.knappe at gmail dot com) */

/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "kVstSequencer.h"

#include <cmath>
#include <cstring>
#include <stdexcept>

thread_local kVstState_t *kVstActiveState = NULL;

#define initialised (kVstActiveState->initialised)
#define nextPressedIdx (kVstActiveState->nextPressedIdx)
#define pressed (kVstActiveState->pressed)

void lock(gboolean deleteShuffled)
{
	MARK();

	ignoreUnused(deleteShuffled);
	((CriticalSection *) kVstActiveState->criticalSection)->enter();
}

void unlock(void)
{
	MARK();

	((CriticalSection *) kVstActiveState->criticalSection)->exit();
}

#define RESET_PATTERN() \
  do { \
	kVstActiveState->lastBlockEndPpq = -1.0; \
  } while (FALSE);

int8_t getShuffle(pattern_t *pattern)
{
	while ((pattern != NULL) && SHUFFLING_WITH_PARENT(pattern) && (PARENT(pattern) != NULL)) {
		pattern = PARENT(pattern);
	}
	return (pattern != NULL) ? SHUFFLE(pattern) : 0;
}

uint8_t getShuffleRate(pattern_t *pattern)
{
	while ((pattern != NULL) && SHUFFLING_WITH_PARENT(pattern) && (PARENT(pattern) != NULL)) {
		pattern = PARENT(pattern);
	}
	return (pattern != NULL) ? SHUFFLE_RATE(pattern) : SHUFFLE_RATE_16TH;
}

static double getShuffleCycleBeats(uint8_t shuffleRate)
{
	return (shuffleRate == SHUFFLE_RATE_8TH) ? 1.0 : 0.5;
}

static double getShuffleMidpoint(int8_t shufflePct)
{
	const double s = (double) jlimit(-100, 100, (int) shufflePct) / 100.0;
	return 0.5 + s * (1.0 / 6.0);
}

/* Maps real DAW PPQ -> warped pattern (musical) PPQ for bipolar swing (-100..+100%). */
double warpPpqForShuffle(double ppq, int8_t shufflePct, uint8_t shuffleRate)
{
	if ((shufflePct == 0) || (ppq < 0.0)) {
		return ppq;
	}

	const double cycleBeats = getShuffleCycleBeats(shuffleRate);
	const double m = getShuffleMidpoint(shufflePct);
	const double cycles = ppq / cycleBeats;
	const double cycleIdx = std::floor(cycles);
	const double u = cycles - cycleIdx;

	double v = 0.0;
	if (u < m) {
		v = (u / m) * 0.5;
	} else {
		v = 0.5 + ((u - m) / (1.0 - m)) * 0.5;
	}

	return (cycleIdx + v) * cycleBeats;
}

/* Inverse mapping: musical PPQ -> real DAW PPQ for sample-accurate event placement. */
static double unwarpPpqForShuffle(double musicalPpq, int8_t shufflePct, uint8_t shuffleRate)
{
	if ((shufflePct == 0) || (musicalPpq < 0.0)) {
		return musicalPpq;
	}

	const double cycleBeats = getShuffleCycleBeats(shuffleRate);
	const double m = getShuffleMidpoint(shufflePct);
	const double cycles = musicalPpq / cycleBeats;
	const double cycleIdx = std::floor(cycles);
	const double v = cycles - cycleIdx;

	double u = 0.0;
	if (v < 0.5) {
		u = (v / 0.5) * m;
	} else {
		u = m + ((v - 0.5) / 0.5) * (1.0 - m);
	}

	return (cycleIdx + u) * cycleBeats;
}

static void doPerformNoteEventStep(noteEventStep_t *noteEventStep,
  MidiBuffer& midiBuffer, int sampleOffset, uint8_t channel)
{
	MARK();

	if (noteEventStep->offNoteEvent != NULL) {
		if (noteEventStep->onNoteEvent == NULL) {
			MidiMessage off =
			  MidiMessage::noteOff(channel,
			  MIDI_PITCH(noteEventStep->offNoteEvent));
			midiBuffer.addEvent(off, sampleOffset);
		} else {
			noteEvent_t *noteEvent =
			  (noteEvent_t *) noteEventStep->offNoteEvent;
			midiMessage_t *midiMessage = getNoteOffMidiMessage(noteEvent);
			fireMidiMessage(midiMessage, NULL);
		}
		if (noteEventStep->offNoteEvent->off.noteOffLink != NULL) {
			notesOff.value = g_slist_delete_link((GSList *) notesOff.value,
			  (GSList *) noteEventStep->offNoteEvent->off.noteOffLink);
			noteEventStep->offNoteEvent->off.noteOffLink = NULL;
		}
	}

	if (noteEventStep->onNoteEvent != NULL) {
		noteEvent_t *offNoteEvent =
		  (noteEvent_t *) noteEventStep->onNoteEvent->on.offNoteEvent;
		MidiMessage on =
		  MidiMessage::noteOn(channel, MIDI_PITCH(noteEventStep->onNoteEvent),
		    ((juce::uint8) ((kVstActiveState->velocity * noteEventStep->onNoteEvent->on.velocity) / 127)));
		midiBuffer.addEvent(on, sampleOffset);
		if (offNoteEvent->off.noteOffLink == NULL) {
			notesOff.value = offNoteEvent->off.noteOffLink =
			  g_slist_prepend(((GSList *) notesOff.value), offNoteEvent);
		}
	}
}

static void doPerformControllerEventStep(pattern_t *pattern,
  controllerEventStep_t *controllerEventStep,
  MidiBuffer& midiBuffer, int sampleOffset, uint8_t channel)
{
	MARK();

	if (controllerEventStep->controllerValue == NULL) {
		return;
	}

	midiBuffer.addEvent(MidiMessage::controllerEvent(channel,
	  pattern->controller.parameter,
	  controllerEventStep->controllerValue->value), sampleOffset);
}

static void performPatternRange(pattern_t *pattern,
  double intervalStartPpq, double intervalEndPpq,
  double blockStartPpq, double beatsPerSample, int numSamples,
  int32_t timeSigNumerator, MidiBuffer& midiBuffer)
{
	MARK();

	for (GSList *cur = (GSList *) pattern->children; cur != NULL;
	  cur = g_slist_next(cur)) {
		performPatternRange((pattern_t *) cur->data,
		  intervalStartPpq, intervalEndPpq,
		  blockStartPpq, beatsPerSample, numSamples,
		  timeSigNumerator, midiBuffer);
	}

	if (IS_ROOT(pattern) || IS_DUMMY(pattern)) {
		return;
	}

	const uint32_t userStepsPerBar = NR_USERSTEPS_PER_BAR(pattern);
	const uint32_t eventStepsPerBar =
	  userStepsPerBar * (uint32_t) EVENTSTEPS_PER_USERSTEP(TYPE(pattern));
	const uint32_t numberOfEventSteps = eventStepsPerBar * NR_BARS(pattern);

	if ((eventStepsPerBar == 0) || (numberOfEventSteps == 0)) {
		return;
	}

	const int8_t shufflePct = ACTUAL_SHUFFLE(pattern);
	const uint8_t shuffleRate = ACTUAL_SHUFFLE_RATE(pattern);
	const double eventStepsPerBeat =
	  (double) eventStepsPerBar / (double) timeSigNumerator;

	const double musStart = warpPpqForShuffle(intervalStartPpq, shufflePct, shuffleRate);
	const double musEnd   = warpPpqForShuffle(intervalEndPpq,   shufflePct, shuffleRate);

	int64_t kStart = (int64_t) std::ceil(musStart * eventStepsPerBeat - 1e-9);
	int64_t kEnd   = (int64_t) std::ceil(musEnd   * eventStepsPerBeat - 1e-9);

	if (kStart < 0) {
		kStart = 0;
	}
	if ((kEnd - kStart) > (int64_t) eventStepsPerBar) {
		kStart = kEnd - (int64_t) eventStepsPerBar;
	}

	const int maxSampleOffset = jmax(0, numSamples - 1);

	for (int64_t k = kStart; k < kEnd; k++) {
		const uint32_t idx = (uint32_t) ((uint64_t) k % numberOfEventSteps);
		const double eventMusPpq = (double) k / eventStepsPerBeat;
		const double eventRealPpq = unwarpPpqForShuffle(eventMusPpq, shufflePct, shuffleRate);
		int sampleOffset = 0;
		if (beatsPerSample > 0.0) {
			sampleOffset = (int) std::llround((eventRealPpq - blockStartPpq) / beatsPerSample);
			sampleOffset = jlimit(0, maxSampleOffset, sampleOffset);
		}

		if (IS_NOTE(pattern)) {
			doPerformNoteEventStep(((noteEventStep_t *) EVENTSTEP_AT(pattern, idx)),
			  midiBuffer, sampleOffset, CHANNEL(pattern));
		} else {
			doPerformControllerEventStep(pattern, ((controllerEventStep_t *)
			  EVENTSTEP_AT(pattern, idx)), midiBuffer, sampleOffset, CHANNEL(pattern));
		}
	}
}

static void addNote(int32_t number)
{
	MARK();

	gboolean ignore = (nextPressedIdx >= (int32_t) ARRAY_SIZE(pressed));

	for (int32_t i = 0; ((!ignore) && (i < nextPressedIdx)); i++) {
		if (pressed[i] == number) {
			ignore = TRUE;
			break;
		}
	}

	if (ignore) {
		goto finish;
	}

	pressed[nextPressedIdx++] = number;

finish:
	return;
}

static void removeNote(int32_t number)
{
	MARK();

	int32_t i = 0;
	int32_t atIndex = -1;

	for (i = 0; i < nextPressedIdx; i++) {
		if (pressed[i] == number) {
			atIndex = i;
			break;
		}
	}

	if (atIndex < 0) {
		goto finish;
	}

	for (i = atIndex; i < (nextPressedIdx - 1); i++) {
		pressed[i] = pressed[i + 1];
	}

	nextPressedIdx--;

finish:
	return;
}

static gboolean setRoot(MidiBuffer& midiBuffer)
{
	MARK();

	pattern_t *root = ((pattern_t *) patterns.root);

	for (const auto metadata : midiBuffer) {
		const auto msg = metadata.getMessage();
		if (msg.isNoteOn()) {
			addNote(msg.getNoteNumber());
			kVstActiveState->velocity = msg.getVelocity();
		} else if (msg.isNoteOff()) {
			removeNote(msg.getNoteNumber());
		}
	}

	patterns.root = NULL;

	if (nextPressedIdx > 0) {
		int32_t idx = pressed[(nextPressedIdx - 1)] - BANK_BASE_MIDI;

		if ((idx >= 0) && (((size_t) idx) < ARRAY_SIZE(banks))) {
			patterns.root = banks[idx];
		}
	}

	return (root != patterns.root);
}

typedef struct {
	gboolean isPlaying;
	double ppqPosition;
	double bpm;
	int32_t timeSigNumerator;
	int numSamples;
} playbackPosition_t;

static void process(
  const playbackPosition_t *currentPositionInfo,
  MidiBuffer& midiBuffer,
  err_t *e)
{
	MARK();

	midiMessage_t *midiMessage = NULL;
	gboolean stopped = FALSE;
	gboolean locked = FALSE;
	volatile GSList *cur = NULL;
	int32_t timeSigNumerator = (currentPositionInfo->timeSigNumerator > 0) ?
	  currentPositionInfo->timeSigNumerator : BEATS_PER_BAR;
	const double bpm = (currentPositionInfo->bpm > 0.0) ? currentPositionInfo->bpm : 120.0;
	const double sampleRate = (kVstActiveState->playbackSampleRate > 0.0)
	  ? kVstActiveState->playbackSampleRate : 48000.0;
	const int numSamples = jmax(1, currentPositionInfo->numSamples);
	const double beatsPerSample = (bpm / 60.0) / sampleRate;

	lock(FALSE);
	locked = TRUE;

	if (live) {
		if (setRoot(midiBuffer)) {
			terror(allNotesOff(e))
		}
	} else {
		nextPressedIdx = 0;
	}

	midiBuffer.clear();

	if (!currentPositionInfo->isPlaying) {
		if (kVstActiveState->isPlaying) {
			terror(allNotesOff(e))
			RESET_PATTERN();
			guiSignalStop();
		}
		stopped = TRUE;
	}

	for (cur = kVstActiveState->midiMessages; cur != NULL; cur = g_slist_next(cur)) {
		MidiMessage mm;
		midiMessage = (midiMessage_t *) cur->data;

		switch (midiMessage->noteOrControllerType) {
			case noteOrControllerTypeNote:
				mm = MidiMessage::noteOff(midiMessage->channel, midiMessage->noteOff.noteNumber);
				break;
			case noteOrControllerTypeController:
				mm = MidiMessage::controllerEvent(midiMessage->channel,
				  midiMessage->controller.parameter,
				  midiMessage->controller.value);
				break;
			default:
				break;
		}

		free(midiMessage); midiMessage = NULL;
		midiBuffer.addEvent(mm, 0);
	}
	g_slist_free((GSList *) kVstActiveState->midiMessages);
	kVstActiveState->midiMessages = NULL;

	if (stopped) {
		goto finish;
	}

	{
		const double blockStartPpq = currentPositionInfo->ppqPosition;
		if ((!(blockStartPpq >= 0.0)) || (blockStartPpq >= 1e12)) {
			stopped = TRUE;
			goto finish;
		}

		double blockEndPpq = blockStartPpq + ((double) numSamples * beatsPerSample);
		double intervalStartPpq = blockStartPpq;

		if ((!kVstActiveState->isPlaying) || (kVstActiveState->lastBlockEndPpq < 0.0) ||
		  (blockStartPpq < (kVstActiveState->lastBlockEndPpq - 1e-4)) ||
		  ((blockStartPpq - kVstActiveState->lastBlockEndPpq) > 0.05)) {
			if (kVstActiveState->isPlaying) {
				terror(allNotesOff(e))
			}
			intervalStartPpq = blockStartPpq;
		} else {
			intervalStartPpq = kVstActiveState->lastBlockEndPpq;
			if (blockEndPpq < intervalStartPpq) {
				blockEndPpq = intervalStartPpq;
			}
		}

		if (patterns.root != NULL) {
			performPatternRange(((pattern_t *) patterns.root),
			  intervalStartPpq, blockEndPpq,
			  blockStartPpq, beatsPerSample, numSamples,
			  timeSigNumerator, midiBuffer);
		}

		kVstActiveState->lastBlockEndPpq = blockEndPpq;

		{
			const double normalizedTick =
			  (blockStartPpq * (double) MAX_EVENTSTEPS_PER_BAR) / (double) timeSigNumerator;
			if ((normalizedTick >= 0.0) && (normalizedTick < 1e18)) {
				const int32_t stepToSignal = (int32_t)
				  ((uint64_t) normalizedTick % (MAX_BARS * MAX_EVENTSTEPS_PER_BAR));
				guiSignalStep(stepToSignal);
			}
		}
	}

finish:
	kVstActiveState->isPlaying = (!stopped) && currentPositionInfo->isPlaying;
	free(midiMessage);
	if (locked)  {
		unlock();
	}
}

static void setupPatterns(err_t *e)
{
	MARK();

	terror(failIfFalse(((patterns.root = allocatePattern(NULL)) != NULL)))

	TYPE(patterns.root) = patternTypeDummy;
	NAME(patterns.root) = kstrdup("<TOP>");
	NR_BARS(patterns.root) = 1;
	NR_STEPS_PER_BAR(patterns.root) = 1;
	
	setSteps(((pattern_t *) patterns.root));
	terror(setDummyStep((pattern_t *) patterns.root, ((dummyUserStep_t *)
	  USERSTEP_AT(patterns.root, 0)), TRUE, e))

finish:
	return;
}

static void setup(err_t *e)
{
	MARK();

	kVstActiveState->criticalSection = new CriticalSection();

	terror(setupPatterns(e))

	initialised = TRUE;

finish:
	return;
}

//==============================================================================
KVstSequencerAudioProcessor::KVstSequencerAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
	MARK();
#if 0
	setOutput("/tmp/kVstSequencer.out", "/tmp/kVstSequencer.err", NULL);
#endif
	memset(&sequencerState, 0, sizeof(sequencerState));
	sequencerState.velocity = 127;
	sequencerState.lastBlockEndPpq = -1.0;
	sequencerState.playbackSampleRate = 48000.0;

	KSequencerStateScope scope(&sequencerState);
	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(setup(e))

finish:
	if (hasFailed(e)) {
		throw std::runtime_error(err2string(e));		
	}
	return;
}

static void teardownSynchronisation(void)
{
	MARK();

	initialised = FALSE;
	kVstActiveState->isPlaying = FALSE;
	kVstActiveState->lastBlockEndPpq = -1.0;
	nextPressedIdx = 0;
	kVstActiveState->editor = NULL;
}

static void teardownPatterns(void)
{
	MARK();

	if ((!live) && (patterns.root != NULL)) {
		freePattern(((pattern_t *) patterns.root));
	}
	patterns.root = NULL;
	live = FALSE;
	kVstActiveState->velocity = 127;

	for (uint32_t i = 0; i < ARRAY_SIZE(banks); i++) {
		if (banks[i] != NULL) {
			freePattern(((pattern_t *) banks[i]));
			banks[i] = NULL;
		}
	}

	g_slist_free((GSList *) notesOff.value);
	notesOff.value = NULL;
	g_slist_free_full((GSList *) kVstActiveState->midiMessages, free);
	kVstActiveState->midiMessages = NULL;
}

static void teardown(void)
{
	MARK();

	teardownSynchronisation();
	teardownPatterns();

	delete (CriticalSection *) kVstActiveState->criticalSection;
	kVstActiveState->criticalSection = NULL;
}

KVstSequencerAudioProcessor::~KVstSequencerAudioProcessor()
{
	MARK();

	KSequencerStateScope scope(&sequencerState);
	teardown();
}

//==============================================================================
const String KVstSequencerAudioProcessor::getName() const
{
	MARK();

    return JucePlugin_Name;
}

bool KVstSequencerAudioProcessor::acceptsMidi() const
{
	MARK();

   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool KVstSequencerAudioProcessor::producesMidi() const
{
	MARK();

   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

double KVstSequencerAudioProcessor::getTailLengthSeconds() const
{
	MARK();

    return 0;
}

int KVstSequencerAudioProcessor::getNumPrograms()
{
	MARK();

    return 1;
/*
	NB: some hosts don't cope very well if you tell them there are 0 programs,
	so this should be at least 1, even if you're not really implementing
	programs.
*/
}

int KVstSequencerAudioProcessor::getCurrentProgram()
{
	MARK();

    return 0;
}

void KVstSequencerAudioProcessor::setCurrentProgram (int index)
{
	MARK();
}

const String KVstSequencerAudioProcessor::getProgramName (int index)
{
	MARK();

    return String();
}

void KVstSequencerAudioProcessor::changeProgramName (int index,
  const String& newName)
{
	MARK();
}

//==============================================================================
void KVstSequencerAudioProcessor::prepareToPlay (double sampleRate,
  int samplesPerBlock)
{
	MARK();

	KSequencerStateScope scope(&sequencerState);
	ignoreUnused(samplesPerBlock);
	if (sampleRate > 0.0) {
		kVstActiveState->playbackSampleRate = sampleRate;
	}
}

void KVstSequencerAudioProcessor::releaseResources()
{
	MARK();

    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool KVstSequencerAudioProcessor::isBusesLayoutSupported
  (const BusesLayout& layouts) const
{
	MARK();

  #if JucePlugin_IsMidiEffect
    ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    if (layouts.getMainOutputChannelSet() != AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void KVstSequencerAudioProcessor::processBlock(AudioSampleBuffer& buffer,
  MidiBuffer& mm)
{
	MARK();

	KSequencerStateScope scope(&sequencerState);
	buffer.clear();

	AudioPlayHead *audioPlayHead = NULL;
	playbackPosition_t currentPositionInfo;
	err_t err;
	err_t *e = &err;

	initErr(e);

	if ((audioPlayHead = getPlayHead()) == NULL) {
		goto finish;
	}

	{
		auto positionInfo = audioPlayHead->getPosition();
		if (!positionInfo.hasValue()) {
			goto finish;
		}
		currentPositionInfo.isPlaying = positionInfo->getIsPlaying() ? TRUE : FALSE;
		currentPositionInfo.ppqPosition = positionInfo->getPpqPosition().orFallback(-1.0);
		currentPositionInfo.bpm = positionInfo->getBpm().orFallback(120.0);
		auto timeSig = positionInfo->getTimeSignature();
		currentPositionInfo.timeSigNumerator =
		  timeSig.hasValue() ? timeSig->numerator : BEATS_PER_BAR;
		currentPositionInfo.numSamples = buffer.getNumSamples();
	}

	terror(process(&currentPositionInfo, mm, e))

finish:
	return;
}

//==============================================================================
bool KVstSequencerAudioProcessor::hasEditor() const
{
	MARK();

    return true; // (change this to false if you choose to not supply an editor)
}

AudioProcessorEditor* KVstSequencerAudioProcessor::createEditor()
{
	MARK();

	KSequencerStateScope scope(&sequencerState);
	return new KVstSequencerAudioProcessorEditor (*this);
}


//==============================================================================
void KVstSequencerAudioProcessor::getStateInformation (MemoryBlock& destData)
{
	MARK();

	KSequencerStateScope scope(&sequencerState);

    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
	uint32_t zero = 0;
	gboolean locked = FALSE;
	MemoryOutputStream *memoryOutputStream = NULL;
	err_t err;
	err_t *e = &err;

	initErr(e);

	memoryOutputStream = new MemoryOutputStream(destData, FALSE);

	lock(TRUE);
	locked = TRUE;

	if (live) {
		terror(failIfFalse(memoryOutputStream->write(&zero, sizeof(zero))))
	} else {
		terror(loadStorePattern(((pattern_t **) &(patterns.root)),
		  memoryOutputStream, FALSE, (pattern_t *) NULL, e))
	}

	for (uint32_t i = 0; i < ARRAY_SIZE(banks); i++) {
		if (banks[i] == NULL) {
			terror(failIfFalse(memoryOutputStream->write(&zero, sizeof(zero))))
			continue;
		}
		terror(loadStorePattern(((pattern_t **) &banks[i]),
		  memoryOutputStream, FALSE, (pattern_t *) NULL, e))
	}

	memoryOutputStream->flush();

finish:
	if (locked)  {
		unlock();
	}
	if (memoryOutputStream != NULL) {
		delete memoryOutputStream;
	}
}

void KVstSequencerAudioProcessor::setStateInformation (const void* data,
  int sizeInBytes)
{
	MARK();
/*
	You should use this method to restore your parameters from this memory
	block, whose contents will have been created by the getStateInformation()
	call.
*/
	KSequencerStateScope scope(&sequencerState);
	uint32_t length = 0;
	gboolean locked = FALSE;
	gboolean stateChanged = FALSE;
	MemoryInputStream *memoryInputStream = NULL;
	pattern_t *pattern = NULL;
	err_t err;
	err_t *e = &err;

	initErr(e);

	memoryInputStream = new MemoryInputStream(data, sizeInBytes, FALSE);

	lock(TRUE);
	locked = TRUE;

	terror(failIfFalse(memoryInputStream->read(&length, sizeof(length))
	  == sizeof(length)))
	if (length != ZERO) {
		terror(memoryInputStream->setPosition((memoryInputStream->getPosition()
		  - sizeof(length))))
		terror(loadStorePattern(((pattern_t **) &pattern),
		  memoryInputStream, TRUE, (pattern_t *) NULL, e))

		stateChanged = TRUE;
		terror(setLive(pattern, e))
		pattern = NULL;
	} else {
		stateChanged = TRUE;
		terror(setLive(NULL, e))
	}

	for (uint32_t i = 0; i < ARRAY_SIZE(banks); i++) {
		if (banks[i] != NULL) {
			freePattern(((pattern_t *) banks[i]));
			banks[i] = NULL;
		}
		if (memoryInputStream->isExhausted()) {
			continue;
		}
		terror(failIfFalse(memoryInputStream->read(&length, sizeof(length))
		  == sizeof(length)))
		if (length == ZERO) {
			continue;
		}
		terror(memoryInputStream->setPosition((
		  memoryInputStream->getPosition() - sizeof(length))))
		terror(loadStorePattern(((pattern_t **) &pattern),
		  memoryInputStream, TRUE, (pattern_t *) NULL, e))
		banks[i] = pattern;
		pattern = NULL;
	}

finish:
	if (stateChanged) {
		guiSignalStateLoaded();
	}
	if (locked)  {
		unlock();
	}
	if (memoryInputStream != NULL) {
		delete memoryInputStream;
	}
	if (pattern != NULL) {
		freePattern(pattern);
	}
 }

//==============================================================================
// This creates new instances of the plugin..
AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
	MARK();

    return new KVstSequencerAudioProcessor();
}
