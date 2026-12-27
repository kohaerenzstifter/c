/* Copyright 2017 Martin Knappe (martin.knappe at gmail dot com) */

/*
  ==============================================================================

    This file was auto-generated!

    It contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include <cctype>
#include <cmath>
#include <memory>

#include "PluginProcessor.h"
#include "PluginEditor.h"

#define WINDOW_WIDTH 880
#define WINDOW_HEIGHT 600
#define EXTENSION ".ksq"
#define FILE_PATTERN "*" EXTENSION

namespace KTheme
{
	static const Colour bgCanvas      (0xff111419);
	static const Colour bgHeader      (0xff161a22);
	static const Colour bgPanel       (0xff191e26);
	static const Colour bgWell        (0xff13171e);
	static const Colour borderSubtle  (0xff2a313e);
	static const Colour borderBright  (0xff3d4759);
	static const Colour textPrimary   (0xffe8edf5);
	static const Colour textMuted     (0xff8a95a8);
	static const Colour textDark      (0xff101318);

	static const Colour playhead      (0xffff7a18);
	static const Colour playheadGlow  (0xffffa94d);
	static const Colour playheadTint  (0x30ff7a18);

	static const Colour btnNeutral    (0xff252c37);
	static const Colour btnNav        (0xff232e40);
	static const Colour btnLive       (0xffd95f14);
	static const Colour btnFile       (0xff212630);
	static const Colour btnStruct     (0xff1c2f38);
	static const Colour btnValues     (0xff2c233d);
	static const Colour btnGroove     (0xff36271c);
	static const Colour btnShift      (0xff1f2633);

	static const Colour stepOff       (0xff1b2029);
	static const Colour stepNoteLow   (0xff0f4c5c);
	static const Colour stepNoteHigh  (0xff26d9f2);
	static const Colour stepCtrlLow   (0xff3e1f70);
	static const Colour stepCtrlHigh  (0xffdf68ff);
	static const Colour stepDummyOn   (0xff10a37f);

	static const Colour slideOff      (0xff1a1f28);
	static const Colour slideOn       (0xffe08a14);
	static const Colour lockOff       (0xff1a1f28);
	static const Colour lockOn        (0xffc93636);

	static const Colour badgeNote     (0xff06b6d4);
	static const Colour badgeCtrl     (0xffa855f7);
	static const Colour badgeDummy    (0xff10b981);
}

class KSequencerLookAndFeel : public LookAndFeel_V4
{
public:
	KSequencerLookAndFeel()
	{
		setColour(ResizableWindow::backgroundColourId, KTheme::bgCanvas);
		setColour(DocumentWindow::backgroundColourId, KTheme::bgHeader);
		setColour(DocumentWindow::textColourId, KTheme::textPrimary);
		setColour(AlertWindow::backgroundColourId, KTheme::bgPanel);
		setColour(AlertWindow::textColourId, KTheme::textPrimary);
		setColour(AlertWindow::outlineColourId, KTheme::borderBright);

		setColour(TextButton::buttonColourId, KTheme::btnNeutral);
		setColour(TextButton::buttonOnColourId, KTheme::playhead);
		setColour(TextButton::textColourOffId, KTheme::textPrimary);
		setColour(TextButton::textColourOnId, KTheme::textDark);

		setColour(ToggleButton::textColourId, KTheme::textPrimary);
		setColour(ToggleButton::tickColourId, KTheme::playhead);
		setColour(ToggleButton::tickDisabledColourId, KTheme::borderBright);

		setColour(Label::backgroundColourId, KTheme::bgWell);
		setColour(Label::textColourId, KTheme::textPrimary);
		setColour(Label::outlineColourId, KTheme::borderSubtle);
		setColour(Label::backgroundWhenEditingColourId, KTheme::bgCanvas);
		setColour(Label::textWhenEditingColourId, KTheme::textPrimary);
		setColour(Label::outlineWhenEditingColourId, KTheme::playhead);

		setColour(TextEditor::backgroundColourId, KTheme::bgWell);
		setColour(TextEditor::textColourId, KTheme::textPrimary);
		setColour(TextEditor::outlineColourId, KTheme::borderSubtle);
		setColour(TextEditor::focusedOutlineColourId, KTheme::playhead);
		setColour(TextEditor::highlightColourId, KTheme::playhead.withAlpha(0.35f));
		setColour(TextEditor::highlightedTextColourId, KTheme::textPrimary);

		setColour(ScrollBar::backgroundColourId, KTheme::bgCanvas);
		setColour(ScrollBar::thumbColourId, KTheme::borderBright);
		setColour(ScrollBar::trackColourId, KTheme::bgWell);

		setColour(Slider::backgroundColourId, KTheme::bgWell);
		setColour(Slider::trackColourId, KTheme::playhead);
		setColour(Slider::thumbColourId, KTheme::playheadGlow);
		setColour(Slider::textBoxTextColourId, KTheme::textPrimary);
		setColour(Slider::textBoxBackgroundColourId, Colours::transparentBlack);
		setColour(Slider::textBoxOutlineColourId, Colours::transparentBlack);
	}

	void drawButtonBackground(Graphics& g, Button& button,
	  const Colour& backgroundColour, bool shouldDrawButtonAsHighlighted,
	  bool shouldDrawButtonAsDown) override
	{
		auto bounds = button.getLocalBounds().toFloat().reduced(1.5f);
		const float corner = 4.0f;

		Colour base = backgroundColour;
		if (!button.isEnabled()) {
			base = base.withMultipliedSaturation(0.35f).withAlpha(0.42f);
		} else if (shouldDrawButtonAsDown) {
			base = base.darker(0.18f);
		} else if (shouldDrawButtonAsHighlighted) {
			base = base.brighter(0.14f);
		}

		ColourGradient grad(base.brighter(0.08f), bounds.getTopLeft(),
		                    base.darker(0.12f), bounds.getBottomLeft(), false);
		g.setGradientFill(grad);
		g.fillRoundedRectangle(bounds, corner);

		Colour border = button.isEnabled()
		  ? (shouldDrawButtonAsHighlighted ? base.brighter(0.45f) : base.brighter(0.22f))
		  : KTheme::borderSubtle.withAlpha(0.45f);
		g.setColour(border);
		g.drawRoundedRectangle(bounds, corner, 1.0f);
	}

	void drawButtonText(Graphics& g, TextButton& button,
	  bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
	{
		ignoreUnused(shouldDrawButtonAsHighlighted, shouldDrawButtonAsDown);

		const float h = (float) button.getHeight();
		const float fontSize = jlimit(9.5f, 13.5f, h * 0.42f);
		g.setFont(Font(FontOptions(fontSize, Font::bold)));

		Colour bg = button.findColour(button.getToggleState()
		  ? TextButton::buttonOnColourId : TextButton::buttonColourId);
		Colour textCol = (bg.getPerceivedBrightness() > 0.58f)
		  ? KTheme::textDark : KTheme::textPrimary;

		if (!button.isEnabled()) {
			textCol = KTheme::textMuted.withAlpha(0.45f);
		}

		g.setColour(textCol);
		auto textBounds = button.getLocalBounds().reduced(3, 1);
		g.drawFittedText(button.getButtonText(), textBounds,
		  Justification::centred, 2, 0.78f);
	}

	void drawToggleButton(Graphics& g, ToggleButton& button,
	  bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
	{
		ignoreUnused(shouldDrawButtonAsDown);

		auto bounds = button.getLocalBounds().toFloat().reduced(2.0f);
		const bool isRadio = (button.getRadioGroupId() != 0);
		const bool ticked = button.getToggleState();
		const float alpha = button.isEnabled() ? 1.0f : 0.42f;

		const float boxSize = jlimit(12.0f, 16.0f, bounds.getHeight() * 0.55f);
		juce::Rectangle<float> box(bounds.getX() + 4.0f,
		  bounds.getCentreY() - boxSize * 0.5f, boxSize, boxSize);

		g.setColour((ticked ? KTheme::playhead : KTheme::bgWell).withAlpha(alpha));
		if (isRadio) {
			g.fillEllipse(box);
		} else {
			g.fillRoundedRectangle(box, 3.0f);
		}

		g.setColour((shouldDrawButtonAsHighlighted ? KTheme::playheadGlow
		  : (ticked ? KTheme::playheadGlow : KTheme::borderBright)).withAlpha(alpha));
		if (isRadio) {
			g.drawEllipse(box, 1.3f);
			if (ticked) {
				g.setColour(KTheme::textDark.withAlpha(alpha));
				g.fillEllipse(box.reduced(boxSize * 0.30f));
			}
		} else {
			g.drawRoundedRectangle(box, 3.0f, 1.3f);
			if (ticked) {
				Path tick;
				tick.startNewSubPath(box.getX() + boxSize * 0.24f, box.getCentreY());
				tick.lineTo(box.getX() + boxSize * 0.44f, box.getBottom() - boxSize * 0.24f);
				tick.lineTo(box.getRight() - boxSize * 0.22f, box.getY() + boxSize * 0.26f);
				g.setColour(KTheme::textDark.withAlpha(alpha));
				g.strokePath(tick, PathStrokeType(2.0f, PathStrokeType::curved,
				  PathStrokeType::rounded));
			}
		}

		g.setColour(KTheme::textPrimary.withAlpha(alpha));
		g.setFont(Font(FontOptions(13.0f, Font::plain)));
		auto textArea = bounds.withLeft(box.getRight() + 7.0f).toNearestInt();
		g.drawFittedText(button.getButtonText(), textArea,
		  Justification::centredLeft, 1, 0.85f);
	}

	void drawScrollbar(Graphics& g, ScrollBar& scrollbar,
	  int x, int y, int width, int height, bool isScrollbarVertical,
	  int thumbStartPosition, int thumbSize, bool isMouseOver,
	  bool isMouseDown) override
	{
		ignoreUnused(scrollbar);

		g.setColour(KTheme::bgCanvas);
		g.fillRect(x, y, width, height);

		if (thumbSize <= 0) {
			return;
		}

		juce::Rectangle<float> thumb;
		if (isScrollbarVertical) {
			thumb = juce::Rectangle<float>((float) x + 2.0f,
			  (float) thumbStartPosition + 1.0f,
			  (float) width - 4.0f, (float) thumbSize - 2.0f);
		} else {
			thumb = juce::Rectangle<float>((float) thumbStartPosition + 1.0f,
			  (float) y + 2.0f,
			  (float) thumbSize - 2.0f, (float) height - 4.0f);
		}

		Colour thumbCol = isMouseDown ? KTheme::playhead
		  : (isMouseOver ? KTheme::borderBright.brighter(0.25f) : KTheme::borderBright);
		g.setColour(thumbCol);
		g.fillRoundedRectangle(thumb, 4.0f);
	}

	void drawLinearSlider(Graphics& g, int x, int y, int width, int height,
	  float sliderPos, float minSliderPos, float maxSliderPos,
	  const Slider::SliderStyle style, Slider& slider) override
	{
		if (style != Slider::LinearBar) {
			LookAndFeel_V4::drawLinearSlider(g, x, y, width, height,
			  sliderPos, minSliderPos, maxSliderPos, style, slider);
			return;
		}

		auto bounds = juce::Rectangle<float>((float) x, (float) y,
		  (float) width, (float) height).reduced(1.5f);
		const float corner = 4.0f;
		const float alpha = slider.isEnabled() ? 1.0f : 0.42f;

		g.setColour(KTheme::bgWell.withAlpha(alpha));
		g.fillRoundedRectangle(bounds, corner);

		const bool isBipolar = (slider.getMinimum() < 0.0) && (slider.getMaximum() > 0.0);
		if (isBipolar) {
			const float zeroPos = slider.getPositionOfValue(0.0);
			const float clampedPos = jlimit(bounds.getX(), bounds.getRight(), sliderPos);
			const float leftX = jmin(zeroPos, clampedPos);
			const float rightX = jmax(zeroPos, clampedPos);
			const float fillW = rightX - leftX;

			if (fillW > 1.0f) {
				auto fillRect = juce::Rectangle<float>(leftX, bounds.getY(),
				  fillW, bounds.getHeight());
				const bool positive = (clampedPos >= zeroPos);
				Colour c1 = positive ? KTheme::btnLive.darker(0.15f) : KTheme::stepNoteLow;
				Colour c2 = positive ? KTheme::playhead : KTheme::badgeNote;
				ColourGradient grad(positive ? c1.withAlpha(alpha) : c2.withAlpha(alpha),
				  fillRect.getTopLeft(),
				  positive ? c2.withAlpha(alpha) : c1.withAlpha(alpha),
				  fillRect.getTopRight(), false);
				g.setGradientFill(grad);
				g.fillRoundedRectangle(fillRect, corner);

				if (fillW >= 3.0f) {
					const float edgeX = positive ? (fillRect.getRight() - 2.0f) : fillRect.getX();
					g.setColour((positive ? KTheme::playheadGlow : KTheme::stepNoteHigh).withAlpha(alpha));
					g.fillRect(edgeX, fillRect.getY() + 2.0f,
					  2.0f, jmax(0.0f, fillRect.getHeight() - 4.0f));
				}
			}

			g.setColour(KTheme::textMuted.withAlpha(0.55f * alpha));
			g.fillRect(zeroPos - 0.5f, bounds.getY() + 2.0f,
			  1.0f, jmax(0.0f, bounds.getHeight() - 4.0f));
		} else {
			const float fillW = jlimit(0.0f, bounds.getWidth(), sliderPos - bounds.getX());
			if (fillW > 1.0f) {
				auto fillRect = bounds.withWidth(fillW);
				Colour fillStart = KTheme::btnLive.darker(0.15f).withAlpha(alpha);
				Colour fillEnd = KTheme::playhead.withAlpha(alpha);
				ColourGradient grad(fillStart, fillRect.getTopLeft(),
				  fillEnd, fillRect.getTopRight(), false);
				g.setGradientFill(grad);
				g.fillRoundedRectangle(fillRect, corner);

				if (fillW >= 4.0f) {
					g.setColour(KTheme::playheadGlow.withAlpha(alpha));
					g.fillRect(fillRect.getRight() - 2.0f, fillRect.getY() + 2.0f,
					  2.0f, jmax(0.0f, fillRect.getHeight() - 4.0f));
				}
			}
		}

		g.setColour((slider.isMouseOverOrDragging() && slider.isEnabled()
		  ? KTheme::playheadGlow : KTheme::borderBright).withAlpha(alpha));
		g.drawRoundedRectangle(bounds, corner, 1.0f);
	}

	Label *createSliderTextBox(Slider& slider) override
	{
		Label *l = LookAndFeel_V4::createSliderTextBox(slider);
		l->setFont(Font(FontOptions(12.5f, Font::bold)));
		l->setJustificationType(Justification::centred);
		return l;
	}
};

typedef enum {
	pickTypeDummy,
	pickTypeMore,
	pickTypeLess
} pickType_t;

typedef void (*fnButtonCallback_t)(void *data);
typedef void (*fnPickNumber_t)(pickType_t pickType);

class HeaderBarComponent;
class StepsViewport;
class SimpleLabel;
class SimpleButton;
class SimpleToggleButton;
class SpinButton;
class DialogComponent;
class StepColumnComponent;

struct KEditorContext
{
	KVstSequencerAudioProcessor& processor;
	std::unique_ptr<KSequencerLookAndFeel> kLookAndFeel;
	struct {
		KVstSequencerAudioProcessorEditor *kVstSequencerAudioProcessorEditor;
		CompositeComponent *compositeComponent;
	} application;
	struct {
		pattern_t *pattern;
		uint32_t bar;
	} current;
	struct {
		pattern_t *pattern;
		uint32_t bar;
		GSList *stepColumns;
		uint32_t userStepsPerBar;
		uint32_t bars;
		uint64_t generation;
		uint64_t lastGeneration;
		StepColumnComponent *lastColumn;
		struct {
			CriticalSection *criticalSection;
			volatile gboolean value;
		} rebuild;
	} signalling;
	volatile gboolean initialised;
	gboolean randomising;
	struct {
		pattern_t *pattern;
		TextEditor *nameEntry;
		void *value;
		gboolean noteSetup;
		union {
			struct {
				SpinButton *valueSpinButton;
			} controllerOrVelocity;
			struct {
				SimpleToggleButton *noteRadios[ARRAY_SIZE(notes)];
				SimpleToggleButton *sharpCheckButton;
				SimpleToggleButton *lockToneCheckButton;
				SpinButton *octaveSpinButton;
				SpinButton *octaveRandRangeSpinButton;
				SimpleLabel *randomDescriptionLabel;
			} note;
		};
	} setupValue;
	struct {
		uint32_t nextPattern;
		pattern_t *parent;
		patternType_t patternType;
		TextEditor *nameEntry;
		SimpleToggleButton *dummyRadio;
		SimpleToggleButton *noteRadio;
		SimpleToggleButton *controllerRadio;
		SpinButton *channelSpinButton;
		SpinButton *controllerSpinButton;
	} createPattern;
	Component::SafePointer<DialogWindow> dialogWindow;
	DialogComponent *activeDialogComponent;
	struct {
		pattern_t *parent;
		pattern_t *hideMe;
	} patternList;
	HeaderBarComponent *headerBar;
	StepsViewport *stepsViewport;
	SimpleButton *parentOrModeButton;
	SimpleButton *topOrAssignOrEditButton;
	SimpleButton *promoteButton;
	SimpleButton *loadButton;
	SimpleButton *storeButton;
	SimpleButton *barsButton;
	SimpleButton *stepsPerBarButton;
	SimpleButton *shuffleWithParentButton;
	SimpleButton *shuffleRateButton;
	Slider *shuffleSlider;
	SimpleButton *childrenButton;
	SimpleButton *siblingsButton;
	SimpleButton *previousButton;
	SimpleButton *nextButton;
	SimpleButton *valuesButton;
	SimpleButton *velocitiesButton;
	SimpleButton *randomiseButton;
	Slider *randomiseSlider;
	SimpleButton *shiftLeftButton;
	SimpleButton *shiftRightButton;
	struct {
		SimpleLabel *label;
		SimpleButton *upButton;
		SimpleButton *downButton;
		fnPickNumber_t fnPickNumber;
		void *ptr;
	} numberPicker;
	std::unique_ptr<FileChooser> activeFileChooser;
	TextEditor *bankNameEntry;

	KEditorContext(KVstSequencerAudioProcessor& p, KVstSequencerAudioProcessorEditor *ed)
	  : processor(p),
	    application{ed, NULL},
	    current{NULL, 0},
	    signalling{NULL, 0, NULL, 0, 0, 0, 0, NULL, {NULL, FALSE}},
	    initialised(FALSE),
	    randomising(FALSE),
	    setupValue{},
	    createPattern{0, NULL, patternTypeDummy, NULL, NULL, NULL, NULL, NULL, NULL},
	    activeDialogComponent(NULL),
	    patternList{NULL, NULL},
	    headerBar(NULL),
	    stepsViewport(NULL),
	    parentOrModeButton(NULL),
	    topOrAssignOrEditButton(NULL),
	    promoteButton(NULL),
	    loadButton(NULL),
	    storeButton(NULL),
	    barsButton(NULL),
	    stepsPerBarButton(NULL),
	    shuffleWithParentButton(NULL),
	    shuffleRateButton(NULL),
	    shuffleSlider(NULL),
	    childrenButton(NULL),
	    siblingsButton(NULL),
	    previousButton(NULL),
	    nextButton(NULL),
	    valuesButton(NULL),
	    velocitiesButton(NULL),
	    randomiseButton(NULL),
	    randomiseSlider(NULL),
	    shiftLeftButton(NULL),
	    shiftRightButton(NULL),
	    numberPicker{NULL, NULL, NULL, NULL, NULL},
	    bankNameEntry(NULL)
	{
	}
};

static thread_local KEditorContext *kVstActiveEditor = NULL;

class KEditorScope
{
public:
	explicit KEditorScope(KEditorContext *ctx) noexcept
	  : prevEditor(kVstActiveEditor),
	    stateScope((ctx != NULL) ? ctx->processor.getSequencerState() : kVstActiveState)
	{
		kVstActiveEditor = ctx;
	}

	~KEditorScope() noexcept
	{
		kVstActiveEditor = prevEditor;
	}

	KEditorScope(const KEditorScope&) = delete;
	KEditorScope& operator=(const KEditorScope&) = delete;

private:
	KEditorContext *prevEditor;
	KSequencerStateScope stateScope;
};

#define kLookAndFeel (kVstActiveEditor->kLookAndFeel)
#define application (kVstActiveEditor->application)
#define current (kVstActiveEditor->current)
#define signalling (kVstActiveEditor->signalling)
#define initialised (kVstActiveEditor->initialised)
#define randomising (kVstActiveEditor->randomising)
#define setupValue (kVstActiveEditor->setupValue)
#define createPattern (kVstActiveEditor->createPattern)
#define dialogWindow (kVstActiveEditor->dialogWindow)
#define activeDialogComponent (kVstActiveEditor->activeDialogComponent)
#define patternList (kVstActiveEditor->patternList)
#define headerBar (kVstActiveEditor->headerBar)
#define stepsViewport (kVstActiveEditor->stepsViewport)
#define parentOrModeButton (kVstActiveEditor->parentOrModeButton)
#define topOrAssignOrEditButton (kVstActiveEditor->topOrAssignOrEditButton)
#define promoteButton (kVstActiveEditor->promoteButton)
#define loadButton (kVstActiveEditor->loadButton)
#define storeButton (kVstActiveEditor->storeButton)
#define barsButton (kVstActiveEditor->barsButton)
#define stepsPerBarButton (kVstActiveEditor->stepsPerBarButton)
#define shuffleWithParentButton (kVstActiveEditor->shuffleWithParentButton)
#define shuffleRateButton (kVstActiveEditor->shuffleRateButton)
#define shuffleSlider (kVstActiveEditor->shuffleSlider)
#define childrenButton (kVstActiveEditor->childrenButton)
#define siblingsButton (kVstActiveEditor->siblingsButton)
#define previousButton (kVstActiveEditor->previousButton)
#define nextButton (kVstActiveEditor->nextButton)
#define valuesButton (kVstActiveEditor->valuesButton)
#define velocitiesButton (kVstActiveEditor->velocitiesButton)
#define randomiseButton (kVstActiveEditor->randomiseButton)
#define randomiseSlider (kVstActiveEditor->randomiseSlider)
#define shiftLeftButton (kVstActiveEditor->shiftLeftButton)
#define shiftRightButton (kVstActiveEditor->shiftRightButton)
#define numberPicker (kVstActiveEditor->numberPicker)
#define activeFileChooser (kVstActiveEditor->activeFileChooser)
#define bankNameEntry (kVstActiveEditor->bankNameEntry)

static void styleButton(Button *button, Colour colour)
{
	if (button != NULL) {
		button->setColour(TextButton::buttonColourId, colour);
	}
}

static juce::Rectangle<int> getSubRectangle(gboolean vertical,
  juce::Rectangle<int> *rectangle, uint32_t fraction)
{
	MARK();

	juce::Rectangle<int> result;

	if (vertical) {
		result = rectangle->removeFromTop(rectangle->getHeight() / fraction);
	} else {
		result = rectangle->removeFromLeft(rectangle->getWidth() / fraction);
	}

	return result;
}

CompositeComponent::CompositeComponent(Component *parent, gboolean vertical) :
  Component(), vertical(vertical)
{
	MARK();

	this->vertical = vertical;

	if (parent != NULL) {
		parent->addAndMakeVisible(this);
	}
}

CompositeComponent::~CompositeComponent()
{
	MARK();

	this->deleteAllChildren();
}

void CompositeComponent::resized()
{
	MARK();

	const Array<Component *> &children = this->getChildren();
	uint32_t fraction = children.size();
	juce::Rectangle<int> rectangle = getLocalBounds();

	for (auto* child : children) {
		juce::Rectangle<int> subRectangle =
		  getSubRectangle(this->vertical, &rectangle, fraction--);
		child->setBounds(subRectangle);
	}
}

class StepsViewport : public Viewport
{
public:
	StepsViewport(Component *parent) :
	  Viewport(), ctx(kVstActiveEditor), stepsComponent(NULL), numSteps(0) {
		MARK();

		this->setScrollBarsShown(FALSE, TRUE);
		this->setScrollBarThickness(10);
		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	virtual ~StepsViewport() override {
		MARK();

		setViewedComponent(NULL, FALSE);
		if (this->stepsComponent != NULL) {
			delete this->stepsComponent;
			this->stepsComponent = NULL;
		}
	}

	void paint(Graphics& g) override {
		KEditorScope scope(this->ctx);
		auto bounds = getLocalBounds().toFloat();
		g.setColour(KTheme::bgWell);
		g.fillRoundedRectangle(bounds, 6.0f);
		g.setColour(KTheme::borderSubtle);
		g.drawRoundedRectangle(bounds.reduced(0.5f), 6.0f, 1.0f);

		if (this->stepsComponent == NULL) {
			auto inner = getLocalBounds().reduced(24);
			if (live) {
				g.setColour(KTheme::playhead);
				g.setFont(Font(FontOptions(20.0f, Font::bold)));
				g.drawFittedText("LIVE MODE", inner.removeFromTop(inner.getHeight() / 2),
				  Justification::centredBottom, 1);
				g.setColour(KTheme::textMuted);
				g.setFont(Font(FontOptions(13.5f, Font::plain)));
				g.drawFittedText("Play MIDI notes C-2 - B+2 to switch pattern banks, or click 'Go Unlive and Edit ...'",
				  inner.reduced(0, 8), Justification::centredTop, 2);
			} else {
				String rootTitle = "Root Pattern (<TOP>)";
				if ((current.pattern != NULL) && (NAME(current.pattern) != NULL)
				  && (NAME(current.pattern)[0] != '\0')
				  && (strcmp(NAME(current.pattern), "<TOP>") != 0)) {
					rootTitle = "Root Pattern: " + String::fromUTF8(NAME(current.pattern));
				}
				g.setColour(KTheme::textPrimary);
				g.setFont(Font(FontOptions(17.0f, Font::bold)));
				g.drawFittedText(rootTitle, inner.removeFromTop(inner.getHeight() / 2),
				  Justification::centredBottom, 1);
				g.setColour(KTheme::textMuted);
				g.setFont(Font(FontOptions(13.5f, Font::plain)));
				g.drawFittedText("Open 'Children ...' to select or create a Note, Controller or Dummy pattern",
				  inner.reduced(0, 8), Justification::centredTop, 2);
			}
		}
	}

	void updateStepsSize() {
		if (this->stepsComponent == NULL) {
			return;
		}
		const int viewW = jmax(1, this->getWidth() - 4);
		const int minStepW = 54;
		const int desiredW = jmax(viewW, (int) this->numSteps * minStepW);
		const bool needsScroll = (desiredW > viewW);
		const int h = jmax(1, this->getHeight() - (needsScroll ? this->getScrollBarThickness() + 2 : 4));
		this->stepsComponent->setSize(desiredW, h);
	}

	void resized() override {
		MARK();

		Viewport::resized();
		updateStepsSize();
	}

	void setStepsComponent(CompositeComponent *stepsComponent, uint32_t stepCount) {
		MARK();

		setViewedComponent(NULL, FALSE);
		if (this->stepsComponent != NULL) {
			delete this->stepsComponent;
		}
		this->stepsComponent = stepsComponent;
		this->numSteps = stepCount;
		if (stepsComponent != NULL) {
			updateStepsSize();
			setViewedComponent(stepsComponent, FALSE);
		}
		repaint();
	}

private:
	KEditorContext *ctx;
	CompositeComponent *stepsComponent;
	uint32_t numSteps;
};


class SimpleLabel : public Label
{
public:
	SimpleLabel(Component *parent, const char *text) : Label(), string(NULL) {
		MARK();

		this->setJustificationType(Justification::centred);
		this->setFont(Font(FontOptions(13.0f, Font::plain)));
		this->setColour(Label::backgroundColourId, KTheme::bgWell);
		this->setColour(Label::textColourId, KTheme::textPrimary);

		if (text != NULL) {
			this->setText(text);
		}
		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	virtual ~SimpleLabel() override {
		MARK();

		if (this->string != NULL) {
			delete this->string;
		}
	}

	void setText(const String &newText, NotificationType notification) {
		MARK();

		this->Label::setText(newText, notification);
	}

	void setText(const char *text) {
		MARK();
		
		String *string = new String(text);
		setText(*string, sendNotificationSync);
		if (this->string != NULL) {
			delete this->string;
		}
		this->string = string;
	}

private:
	String *string;
};

class StepHeaderComponent : public Component
{
public:
	StepHeaderComponent(Component *parent, uint32_t stepNumber, int beatLevel)
	  : stepNumber(stepNumber), beatLevel(beatLevel), playheadActive(false)
	{
		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	void setPlayheadActive(bool active) {
		if (this->playheadActive != active) {
			this->playheadActive = active;
			repaint();
		}
	}

	void paint(Graphics& g) override {
		auto bounds = getLocalBounds().toFloat().reduced(1.5f, 1.0f);
		const float corner = 4.0f;

		Colour bg = KTheme::bgWell;
		Colour topStripe = KTheme::borderSubtle;
		if (this->playheadActive) {
			bg = KTheme::playhead;
			topStripe = KTheme::playheadGlow;
		} else if (this->beatLevel >= 3) {
			bg = Colour(0xff2a3342);
			topStripe = KTheme::playhead;
		} else if (this->beatLevel == 2) {
			bg = Colour(0xff212936);
			topStripe = Colour(0xff38bdf8);
		} else if (this->beatLevel == 1) {
			bg = Colour(0xff1b212c);
			topStripe = Colour(0xff3c485c);
		} else {
			bg = Colour(0xff161b23);
			topStripe = Colour(0xff242b37);
		}

		g.setColour(bg);
		g.fillRoundedRectangle(bounds, corner);

		g.setColour(topStripe);
		g.fillRoundedRectangle(bounds.getX() + 2.0f, bounds.getY() + 1.0f,
		  bounds.getWidth() - 4.0f, 3.0f, 1.5f);

		const float ledSize = 5.5f;
		const float ledX = bounds.getX() + 5.0f;
		const float ledY = bounds.getCentreY() - ledSize * 0.5f + 1.5f;
		if (this->playheadActive) {
			g.setColour(Colours::white.withAlpha(0.95f));
			g.fillEllipse(ledX, ledY, ledSize, ledSize);
		} else {
			g.setColour(KTheme::borderBright.withAlpha(0.65f));
			g.fillEllipse(ledX, ledY, ledSize, ledSize);
		}

		g.setColour(this->playheadActive ? KTheme::textDark
		  : (this->beatLevel >= 2 ? KTheme::textPrimary : KTheme::textMuted));
		g.setFont(Font(FontOptions(12.0f,
		  (this->playheadActive || this->beatLevel >= 2) ? Font::bold : Font::plain)));
		auto textArea = bounds.withTrimmedTop(3.0f).withTrimmedLeft(10.0f).toNearestInt();
		g.drawFittedText(String((int) this->stepNumber), textArea,
		  Justification::centred, 1);
	}

private:
	uint32_t stepNumber;
	int beatLevel;
	bool playheadActive;
};

class StepColumnComponent;

#define SIGNALLING
#define SIGNALLING_MUX

#ifdef SIGNALLING
static void setColumnPlayhead(StepColumnComponent *column, bool active);

static void unsignalStep()
{
	MARK();

	if (signalling.lastColumn == NULL) {
		goto finish;
	}

	if (signalling.generation != signalling.lastGeneration) {
		signalling.lastColumn = NULL;
		goto finish;
	}

	setColumnPlayhead(signalling.lastColumn, false);
	signalling.lastColumn = NULL;

finish:
	return;
}

static void doSignalStep(int step)
{
	MARK();

	int minStep = 0;
	int maxStep = 0;

	if ((signalling.stepColumns == NULL) || (signalling.userStepsPerBar == 0) ||
	  (signalling.bars == 0)) {
		goto finish;
	}

	if (signalling.pattern != NULL) {
		const int8_t shuf = ACTUAL_SHUFFLE(signalling.pattern);
		if (shuf != 0) {
			const uint8_t rate = ACTUAL_SHUFFLE_RATE(signalling.pattern);
			const double ppq = (double) step / (double) MAX_EVENTSTEPS_PER_BEAT;
			const double warpedPpq = warpPpqForShuffle(ppq, shuf, rate);
			step = (int) std::floor(warpedPpq * (double) MAX_EVENTSTEPS_PER_BEAT + 1e-6);
		}
	}

	step /= (MAX_EVENTSTEPS_PER_BAR / signalling.userStepsPerBar);
	step %= (signalling.userStepsPerBar * signalling.bars);
	minStep = signalling.bar * signalling.userStepsPerBar;
	maxStep = minStep + signalling.userStepsPerBar - 1;

	unsignalStep();

	if ((step < minStep) || (step > maxStep)) {
		goto finish;
	}

	step -= minStep;

	signalling.lastColumn =
	  (StepColumnComponent *) g_slist_nth_data(signalling.stepColumns, step);

	if (signalling.lastColumn != NULL) {
		setColumnPlayhead(signalling.lastColumn, true);
		signalling.lastGeneration = signalling.generation;
	}

finish:
	return;
}
#endif
static void destroyDialog(void);
static void enterPattern(pattern_t *pattern);

void KVstSequencerAudioProcessorEditor::handleCommandMessage(int commandId)
{
	MARK();

	KEditorScope scope(this->ctx.get());

	if (!initialised) {
		return;
	}

	if (commandId == -2) {
		destroyDialog();
		enterPattern(((pattern_t *) patterns.root));
		return;
	}

#ifdef SIGNALLING
#ifdef SIGNALLING_MUX
	gboolean locked = FALSE;
	err_t err;
	err_t *e = &err;

	initErr(e);

	if (signalling.rebuild.value || (signalling.rebuild.criticalSection == NULL)) {
		goto finish;
	}
	signalling.rebuild.criticalSection->enter();
	locked = TRUE;
	if (signalling.rebuild.value) {
		goto finish;
	}
#endif
	if (commandId < 0) {
		unsignalStep();
	} else {
		doSignalStep(commandId);
	}

#ifdef SIGNALLING_MUX
finish:
	if (locked) {
		signalling.rebuild.criticalSection->exit();
	}
#endif
#endif
}

void guiSignalStep(int step)
{
	MARK();

	KVstSequencerAudioProcessorEditor *ed =
	  (kVstActiveState != NULL)
	    ? (KVstSequencerAudioProcessorEditor *) kVstActiveState->editor : NULL;
	if (ed != NULL) {
		ed->postCommandMessage(step);
	}
}

void guiSignalStop(void)
{
	MARK();

	KVstSequencerAudioProcessorEditor *ed =
	  (kVstActiveState != NULL)
	    ? (KVstSequencerAudioProcessorEditor *) kVstActiveState->editor : NULL;
	if (ed != NULL) {
		ed->postCommandMessage(-1);
	}
}

void guiSignalStateLoaded(void)
{
	MARK();

	KVstSequencerAudioProcessorEditor *ed =
	  (kVstActiveState != NULL)
	    ? (KVstSequencerAudioProcessorEditor *) kVstActiveState->editor : NULL;
	if (ed != NULL) {
		ed->postCommandMessage(-2);
	}
}

static void slide(uint32_t idx, err_t *e)
{
	MARK();

	noteUserStep_t *noteUserStep =
	  (noteUserStep_t *) (USERSTEP_AT(current.pattern, idx));

	terror(setSlide(current.pattern, noteUserStep,
	  (!noteUserStep->slide), idx, e))

finish:
	return;
}

class SimpleButtonListener : public Button::Listener
{
public:
	SimpleButtonListener(fnButtonCallback_t callback, void *data) : 
	  ctx(kVstActiveEditor), callback(callback), data(data) {
		MARK();
	}

	virtual ~SimpleButtonListener() override {
		MARK();
	}

    void buttonClicked(Button *button) override {
		MARK();

		ignoreUnused(button);
		KEditorScope scope(this->ctx);
		this->callback(this->data);
	}

	void buttonStateChanged(Button *button) override {
		MARK();
	}

private:
	KEditorContext *ctx;
	fnButtonCallback_t callback;
	void *data;
};

class SimpleButton : public TextButton
{
public:
	SimpleButton(Component *parent, const char *text,
	  fnButtonCallback_t callback, void *data) :
	  TextButton(text), listener(NULL) {
		MARK();

		if (callback != NULL) {
			this->listener = new SimpleButtonListener(callback, data);
			this->addListener(this->listener);
		}

		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	virtual ~SimpleButton() override {
		MARK();

		if (this->listener != NULL) {
			this->removeListener(this->listener);
			delete this->listener;
			this->listener = NULL;
		}
	}

private:
	SimpleButtonListener *listener;
};

class StepPadButton : public SimpleButton
{
public:
	StepPadButton(Component *parent, const char *text,
	  fnButtonCallback_t callback, void *data)
	  : SimpleButton(parent, text, callback, data),
	    hasMeter(false), meterLevel(0.0f), meterColour(KTheme::badgeNote),
	    playheadActive(false)
	{
	}

	void setMeter(float normalizedLevel, Colour colour) {
		this->hasMeter = true;
		this->meterLevel = jlimit(0.0f, 1.0f, normalizedLevel);
		this->meterColour = colour;
		repaint();
	}

	void setPlayheadActive(bool active) {
		if (this->playheadActive != active) {
			this->playheadActive = active;
			repaint();
		}
	}

	void paintButton(Graphics& g, bool shouldDrawButtonAsHighlighted,
	  bool shouldDrawButtonAsDown) override
	{
		SimpleButton::paintButton(g, shouldDrawButtonAsHighlighted,
		  shouldDrawButtonAsDown);

		auto bounds = getLocalBounds().toFloat().reduced(1.5f);

		if (this->hasMeter) {
			auto barTrack = juce::Rectangle<float>(
			  bounds.getX() + 4.0f, bounds.getBottom() - 6.5f,
			  jmax(0.0f, bounds.getWidth() - 8.0f), 3.5f);
			g.setColour(KTheme::bgCanvas.withAlpha(0.55f));
			g.fillRoundedRectangle(barTrack, 1.5f);

			auto barFill = barTrack.withWidth(barTrack.getWidth() * this->meterLevel);
			g.setColour(this->meterColour.brighter(0.35f));
			g.fillRoundedRectangle(barFill, 1.5f);
		}

		if (this->playheadActive) {
			g.setColour(KTheme::playhead.withAlpha(0.32f));
			g.fillRoundedRectangle(bounds, 4.0f);
			g.setColour(KTheme::playheadGlow);
			g.drawRoundedRectangle(bounds.reduced(0.5f), 4.0f, 2.2f);
		}
	}

private:
	bool hasMeter;
	float meterLevel;
	Colour meterColour;
	bool playheadActive;
};

class StepColumnComponent : public CompositeComponent
{
public:
	StepColumnComponent(Component *parent, bool isNotePattern)
	  : CompositeComponent(parent, TRUE), isNotePattern(isNotePattern),
	    playheadActive(false), header(NULL), stepLockBtn(NULL),
	    padBtn(NULL), slideBtn(NULL), slideLockBtn(NULL)
	{
	}

	void setWidgets(StepHeaderComponent *h, SimpleButton *sLock,
	  StepPadButton *pad, SimpleButton *slide, SimpleButton *slLock)
	{
		this->header = h;
		this->stepLockBtn = sLock;
		this->padBtn = pad;
		this->slideBtn = slide;
		this->slideLockBtn = slLock;
	}

	void setPlayheadActive(bool active) {
		if (this->playheadActive != active) {
			this->playheadActive = active;
			if (this->header != NULL) {
				this->header->setPlayheadActive(active);
			}
			if (this->padBtn != NULL) {
				this->padBtn->setPlayheadActive(active);
			}
			repaint();
		}
	}

	void paint(Graphics& g) override {
		auto bounds = getLocalBounds().toFloat().reduced(1.0f);
		g.setColour(this->playheadActive ? KTheme::playheadTint : Colour(0xff151921));
		g.fillRoundedRectangle(bounds, 5.0f);
		if (this->playheadActive) {
			g.setColour(KTheme::playhead.withAlpha(0.85f));
			g.drawRoundedRectangle(bounds.reduced(0.5f), 5.0f, 1.5f);
		}
	}

	void resized() override {
		auto area = getLocalBounds().reduced(2, 3);
		const int headerH = jlimit(22, 30, area.getHeight() / 8);
		const int smallH = jlimit(20, 26, area.getHeight() / 9);

		if (this->header != NULL) {
			this->header->setBounds(area.removeFromTop(headerH));
		}
		area.removeFromTop(2);
		if (this->stepLockBtn != NULL) {
			this->stepLockBtn->setBounds(area.removeFromTop(smallH));
		}
		if (this->isNotePattern) {
			if (this->slideLockBtn != NULL) {
				this->slideLockBtn->setBounds(area.removeFromBottom(smallH));
			}
			if (this->slideBtn != NULL) {
				this->slideBtn->setBounds(area.removeFromBottom(smallH + 2));
			}
			area.removeFromBottom(2);
		}
		area.removeFromTop(2);
		if (this->padBtn != NULL) {
			this->padBtn->setBounds(area);
		}
	}

private:
	bool isNotePattern;
	bool playheadActive;
	StepHeaderComponent *header;
	SimpleButton *stepLockBtn;
	StepPadButton *padBtn;
	SimpleButton *slideBtn;
	SimpleButton *slideLockBtn;
};

static void setColumnPlayhead(StepColumnComponent *column, bool active)
{
	if (column != NULL) {
		column->setPlayheadActive(active);
	}
}

class SimpleTextEditor : public TextEditor 
{
public:
	SimpleTextEditor(CompositeComponent *parent) : TextEditor () {
		MARK();

		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	virtual ~SimpleTextEditor() override {
		MARK();
	}

private:
};

class SimpleToggleButton : public ToggleButton
{
public:
	SimpleToggleButton(CompositeComponent *parent, const char *text,
	  fnButtonCallback_t callback, void *data) :
	  ToggleButton(text), listener(NULL) {
		MARK();

		if (callback != NULL) {
			this->listener = new SimpleButtonListener(callback, data);
			this->addListener(this->listener);
		}

		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	virtual ~SimpleToggleButton() override {
		MARK();

		if (this->listener != NULL) {
			this->removeListener(this->listener);
			delete this->listener;
			this->listener = NULL;
		}
	}

private:
	SimpleButtonListener *listener;
};

static char *intToString(int32_t number);
static SimpleLabel *getLabel(Component *parent, const char *text);
static SimpleButton *getSimpleButton(Component *parent,
  const char *text, fnButtonCallback_t callback, void *data);
static void render(void);
static void cbDecrement(void *data);
static void cbIncrement(void *data);

#define ELEVEN (11)

class SpinButton : public CompositeComponent, Label::Listener
{
public:
	typedef void (*valueChangedListener_t)(void);

	int32_t (*more)(int32_t value);
	int32_t (*less)(int32_t value);
	gboolean enabled;
	SimpleLabel *label;
	int32_t value;

	SpinButton(CompositeComponent *parent,
	  int32_t min, int32_t max, int32_t value,
	  int32_t (*more)(int32_t value) = NULL,
	  int32_t (*less)(int32_t value) = NULL, gboolean editable = TRUE,
	  valueChangedListener_t valueChangedListener = NULL) :
	  CompositeComponent(parent, FALSE), ctx(kVstActiveEditor), min(min), max(max), value(value),
	  enabled(TRUE), more(more), less(less), valueChangedListener(valueChangedListener) {
		MARK();

		this->downButton = getSimpleButton(this, "-", cbDecrement, this);
		this->label = getLabel(this, intToString(this->value));
		this->label->addListener(this);

		if (editable) {
			this->label->setEditable(TRUE, FALSE, TRUE); 
		}

		this->upButton = getSimpleButton(this, "+", cbIncrement, this);

		setEnabled();
	}
    virtual ~SpinButton() override {
		MARK();

		if (this->label != NULL) {
			this->label->removeListener(this);
		}
	}

	void setValue(int32_t value, err_t *e, gboolean notify = FALSE) {
		MARK();

		defineError()

		terror(failIfFalse(((value >= this->min)&&(value <= this->max))))

		this->value = value;
		this->label->setText(intToString(value));
		this->setEnabled();

		if (notify && (valueChangedListener != NULL)) {
			valueChangedListener();
		}

finish:
		return;
	}

	int32_t getValue(void) {
		MARK();

		return this->value;
	}

	void setButtonsEnabled(void) {
		MARK();

		this->downButton->setEnabled(this->value > this->min);
		this->upButton->setEnabled(this->value < this->max);
	}

	virtual void setEnabled(gboolean enabled) {
		MARK();

		this->enabled = enabled;
		this->label->setEnabled(enabled);
		if (enabled) {
			setButtonsEnabled();
		} else {
			this->downButton->setEnabled(FALSE);
			this->upButton->setEnabled(FALSE);
		}
	}

	virtual void setEnabled(void) {
		MARK();

		this->setEnabled(this->enabled);
	}

	virtual void labelTextChanged(Label *label) override {
		MARK();

		KEditorScope scope(this->ctx);
		char *copy = kstrdup(label->getText(FALSE).toRawUTF8());
		gchar *string = g_strstrip(((gchar *) copy));
		uint32_t i = 0;
		int32_t number = 0;
		gboolean valid = TRUE;
		uint32_t startIdx = 1;
		gboolean zeroLength = TRUE;

		if (string[0] == '-') {
			valid = (string[1] != '0');
		} else if (string[0] == '0') {
			valid = (string[1] == '\0');
			zeroLength = FALSE;
		} else {
			startIdx = 0;
		}

		for (i = startIdx; string[i] != '\0'; i++) {
			if (!valid){
				break;
			}

			zeroLength = FALSE;

			if (!isdigit((unsigned char) string[i])) {
				valid = FALSE;
			}

			number = (number * 10) + (string[i] - '0');
		}

		if (zeroLength) {
			valid = FALSE;
		}

		if (string[0] == '-') {
			number = -number;
		}

		if ((number < this->min)||(number > this->max)) {
			valid = FALSE;
		}

		if (valid) {
			this->value = number;
			if (valueChangedListener != NULL) {
				valueChangedListener();
			}
		} else {
			char buffer[ELEVEN];
			snprintf(buffer, sizeof(buffer), "%d", this->value);
			((SimpleLabel *) label)->setText(buffer);
		}

		this->setEnabled();
		free(copy);
	}

	virtual void editorShown(Label *label, TextEditor &textEditor) override {
		MARK();
	}

	virtual void editorHidden(Label *label, TextEditor &textEditor) override {
		MARK();
	}
	valueChangedListener_t getValueChangedListener(void) {
		return valueChangedListener;
	}

private:
	KEditorContext *ctx;
	SimpleButton *downButton;
	SimpleButton *upButton;
	int32_t min;
	int32_t max;
	String *lastResult;
	valueChangedListener_t valueChangedListener;
};

static void cbDecrement(void *data)
{
	MARK();

	SpinButton *spinButton = (SpinButton *) data;
	int32_t value = spinButton->value;

	if (spinButton->more == NULL) {
		value--;
	} else {
		value = spinButton->less(value);
	}

	spinButton->setValue(value, NULL, TRUE);
}

static void cbIncrement(void *data)
{
	MARK();

	SpinButton *spinButton = (SpinButton *) data;
	int32_t value = spinButton->value;

	if (spinButton->more == NULL) {
		value++;
	} else {
		value = spinButton->more(value);
	}

	spinButton->setValue(value, NULL, TRUE);
}

class DialogComponent : public Component
{
public:
	DialogComponent(CompositeComponent * (*fnGetDialog) (DialogComponent *)) : 
	  Component(), ctx(kVstActiveEditor), compositeComponent(NULL) {
		MARK();

		this->compositeComponent = fnGetDialog(this);
		if (this->compositeComponent != NULL) {
			this->compositeComponent->setBounds(getLocalBounds());
		}
	}

    virtual ~DialogComponent();

	void setDialogSize(int width, int height) {
		MARK();

		this->setSize(width, height);
	}

	void resized() override {
		KEditorScope scope(this->ctx);
		if (this->compositeComponent != NULL) {
			this->compositeComponent->setBounds(getLocalBounds());
		}
	}

	CompositeComponent *getCompositeComponent(void) {
		MARK();

		return this->compositeComponent;
	}

private:
	KEditorContext *ctx;
	CompositeComponent *compositeComponent;
};

DialogComponent::~DialogComponent()
{
	MARK();

	KEditorScope scope(this->ctx);
	if (activeDialogComponent == this) {
		activeDialogComponent = NULL;
		bankNameEntry = NULL;
		if (application.compositeComponent != NULL) {
			application.compositeComponent->setEnabled(TRUE);
		}
	}

	delete this->compositeComponent;
}

static void layout(Component *parent, Component *laymeOut)
{
	MARK();

	juce::Rectangle<int> rectangle = parent->getLocalBounds();

	laymeOut->setSize(rectangle.getWidth(), rectangle.getHeight());
}

static void destroyDialog(void)
{
	MARK();

	DialogWindow *window = dialogWindow.getComponent();
	dialogWindow = (DialogWindow *) NULL;
	activeDialogComponent = NULL;

	if (window != NULL) {
		window->setLookAndFeel(NULL);
		window->setVisible(false);
		window->exitModalState(0);
	}

	if (application.compositeComponent != NULL) {
		application.compositeComponent->setEnabled(TRUE);
	}
}

static CompositeComponent *getPatternListDialog(
  DialogComponent *dialogComponent);
static void showDialog(CompositeComponent *(*fnGetDialog) (DialogComponent *));

static SimpleToggleButton *getSimpleToggleButton(CompositeComponent *parent, const char *text, int groupId, fnButtonCallback_t callback, void *data)
{
	MARK();

	SimpleToggleButton *result =
	  new SimpleToggleButton(parent, text, callback, data);

	if (groupId >= 0) {
		result->setRadioGroupId(groupId, sendNotificationSync);
	}

	return result;
}

static CompositeComponent *getBoxWithLabel(Component *parent,
  gboolean vertical, const char *labelText);

static SimpleTextEditor *getTextEditor(CompositeComponent *parent)
{
	//TODO: remove this delegate function

	MARK();

	SimpleTextEditor *result = new SimpleTextEditor(parent);

	return result;
}

static SpinButton *getSpinButton(CompositeComponent *parent, int32_t min,    
  int32_t max, int value, int32_t (*more)(int32_t value) = NULL,
  int32_t (*less)(int32_t value) = NULL, gboolean editable = TRUE, void (*valueChangedListener)(void) = NULL)
{
	MARK();

	SpinButton *result =
	  new SpinButton(parent, min, max, value, more, less, editable, valueChangedListener);

	return result;
}

static pattern_t *creatPattern(pattern_t *parent, const char *name,
  patternType_t patternType, uint8_t channel, uint8_t parameter)
{
	MARK();

	pattern_t *result = allocatePattern(parent);

	PARENT(result) = parent;
	NAME(result) = kstrdup(name);
	NR_BARS(result) = NR_BARS(parent);
	NR_USERSTEPS_PER_BAR(result) = NR_USERSTEPS_PER_BAR(parent);
	TYPE(result) = patternType;

	if (IS_DUMMY(result)) {
		goto finish;
	}

	CHANNEL(result) = channel;

	if (IS_NOTE(result)) {
		goto finish;
	}

	PARAMETER(result) = parameter;

finish:
	return result;
}

static void cbDoAddPattern(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;
	pattern_t  *pattern = NULL;
	gboolean locked = FALSE;
	String nameString = createPattern.nameEntry->getText();
	const char *name = nameString.toRawUTF8();

	initErr(e);

	if (name[0] == '\0') {
		name = intToString(createPattern.nextPattern++);
	}

	pattern = creatPattern(createPattern.parent, name,  
	  createPattern.patternType,  createPattern.channelSpinButton->value,
	  createPattern.controllerSpinButton->value);

	lock(TRUE);
	locked = TRUE;

	terror(adjustSteps(pattern, NR_BARS(pattern),
	  NR_USERSTEPS_PER_BAR(pattern), 0, e))

	CHILDREN(createPattern.parent) =
	  g_slist_append((GSList *) CHILDREN(createPattern.parent), pattern);


	unlock();
	locked = FALSE;

	render();

	showDialog(getPatternListDialog);

finish:
	if (locked) {
		unlock();
	}
}

static void setChannelEnabled(void)
{
	MARK();

	createPattern.channelSpinButton->setEnabled(
	  !(createPattern.patternType == patternTypeDummy));
}

static void setControllerEnabled(void)
{
	MARK();

	createPattern.controllerSpinButton->setEnabled(
	  (createPattern.patternType == patternTypeController));
}

static void cbSelectPatternType(void *data)
{
	MARK();

	createPattern.patternType = ((patternType_t) GPOINTER_TO_UINT(data));

	setChannelEnabled();
	setControllerEnabled();
}

static void cbSelectTone(void *data)
{
	MARK();

	uint32_t idx = GPOINTER_TO_UINT(data);

	setupValue.note.sharpCheckButton->setEnabled(notes[idx].sharpable);
}

static CompositeComponent *getValuesDialog(DialogComponent *dialogComponent);
static CompositeComponent *getVelocitiesDialog(
  DialogComponent *dialogComponent);

static void cbSetupNoteValue(void *data)
{
	MARK();

	GSList *value = NULL;
	GSList *backupVelocity = NULL;
	gboolean locked = FALSE;
	noteValue_t *appendMe = NULL;
	uint8_t note = 0;
	uint32_t i = 0;
	char namebuffer[50];
	noteValue_t *noteValue = (noteValue_t *) data;
	int8_t octave = setupValue.note.octaveSpinButton->value;
	gboolean sharp = FALSE;
	String nameString = setupValue.nameEntry->getText();
	const char *name = nameString.toRawUTF8();

	err_t err;
	err_t *e = &err;

	initErr(e);

	for (uint32_t i = 0; i < ARRAY_SIZE(notes); i++) {
		if (setupValue.note.noteRadios[i]->getToggleState()) {
			note = notes[i].name;

			if (notes[i].sharpable) {
				sharp = setupValue.note.sharpCheckButton->getToggleState();
			}

			break;
		}
	}

	lock(TRUE);
	locked = TRUE;

	terror(unsoundPattern(setupValue.pattern, e))

	if (noteValue == NULL) {
		appendMe = noteValue = allocateNoteValue();
	} else {
		free((char *) noteValue->name);
	}

	if (name[0] == '\0') {
#define NAMEFORMAT "%c%s %d"
		snprintf(namebuffer, sizeof(namebuffer), NAMEFORMAT,
		  NOTE2CHAR(note), sharp ? "#" : "", octave);
		name = namebuffer;
	}

	noteValue->name = kstrdup(name);
	noteValue->note = note;
	noteValue->sharp = sharp;
	noteValue->octave = octave;

	if (appendMe != NULL) {
		VALUES(setupValue.pattern) =
		  g_slist_append(VALUES(setupValue.pattern), appendMe);
	}

	value = g_slist_find(VALUES(setupValue.pattern), noteValue);

	for (i = 0; i < NR_USERSTEPS(setupValue.pattern); i++) {
		noteUserStep_t *noteUserStep =
		  (noteUserStep_t *) USERSTEP_AT(setupValue.pattern, i);

		if (noteUserStep->value != value) {
			continue;
		}

		backupVelocity = noteUserStep->velocity;
		terror(setNoteStep(setupValue.pattern, noteUserStep, NULL,
		  NULL, i, e))
		terror(setNoteStep(setupValue.pattern, noteUserStep, value,
		  backupVelocity, i, e))
	}

	render();

	showDialog(getValuesDialog);

finish:
	if (locked) {
		unlock();
	}
}

static void cbTriggerControllerValue(void *data)
{
	MARK();

	midiMessage_t *midiMessage = NULL;
	gboolean locked = FALSE;
	uint8_t intValue = setupValue.controllerOrVelocity.valueSpinButton->value;
	err_t err;
	err_t *e = &err;

	initErr(e);

	lock(FALSE);
	locked = TRUE;

	midiMessage =
	  getControllerMidiMessage(setupValue.pattern->controller.parameter,
	  intValue, CHANNEL(setupValue.pattern));
	fireMidiMessage(midiMessage, NULL);

finish:
	if (locked) {
		unlock();
	}
}

static void cbSetupControllerValue(void *data)
{
	MARK();

	controllerValue_t *appendMe = NULL;
	GSList *velocity = NULL;
	GSList *backupValue = NULL;
	gboolean locked = FALSE;
	uint32_t i = 0;
	controllerValue_t *controllerValue = (controllerValue_t *) data;
	String nameString = setupValue.nameEntry->getText();
	const char *name = nameString.toRawUTF8();
	uint8_t intValue = setupValue.controllerOrVelocity.valueSpinButton->value;
	err_t err;
	err_t *e = &err;

	initErr(e);

	lock(TRUE);
	locked = TRUE;

	if (controllerValue == NULL) {
		appendMe = controllerValue = allocateControllerValue();
	} else {
		free((char *) controllerValue->name);
	}

	if (name[0] == '\0') {
		name = intToString(intValue);
	}

	controllerValue->value = intValue;
	controllerValue->name = kstrdup(name);

	if (appendMe != NULL) {
		if (IS_NOTE(current.pattern)) {
			VELOCITIES(current.pattern) =
			  g_slist_append(VELOCITIES(setupValue.pattern), appendMe);
		} else {
			VALUES(setupValue.pattern) =
			  g_slist_append(VALUES(setupValue.pattern), appendMe);
		}
	}

	if (IS_NOTE(current.pattern)) {
		velocity =
		  g_slist_find(VELOCITIES(setupValue.pattern), controllerValue);

		for (i = 0; i < NR_USERSTEPS(setupValue.pattern); i++) {
			noteUserStep_t *noteUserStep =
			  (noteUserStep_t *) USERSTEP_AT(setupValue.pattern, i);

			if (noteUserStep->velocity != velocity) {
				continue;
			}
			backupValue = noteUserStep->value;
			terror(setNoteStep(setupValue.pattern, noteUserStep, NULL,
			  NULL, i, e))
			terror(setNoteStep(setupValue.pattern, noteUserStep, backupValue,
			  velocity, i, e))
		}
	}

	render();

	if (IS_NOTE(current.pattern)) {
		showDialog(getVelocitiesDialog);
	} else {
		showDialog(getValuesDialog);
	}

finish:
	if (locked) {
		unlock();
	}
}

#define MIN_OCTAVE (-2)
#define MAX_OCTAVE (8)
#define MAX_OCTAVE_RAND_RANGE (MAX_OCTAVE - MIN_OCTAVE + 1)

static void getLowestAndHighest(int32_t base, uint32_t range,
  int32_t *lowest, int32_t *highest)
{
	MARK();

	uint32_t half = (range / 2);
	int32_t lwst = -1;
	int32_t hghst = -1;

	if (lowest == NULL) {
		lowest = &lwst;
	}
	if (highest == NULL) {
		highest = &hghst;
	}

	(*lowest) = (base - half);
	(*highest) = (base + half);

	if ((*lowest) < MIN_OCTAVE) {
		(*highest) += (MIN_OCTAVE - (*lowest));
		(*lowest) = MIN_OCTAVE;
	} else if ((*highest) > MAX_OCTAVE) {
		(*lowest) -= ((*highest) - MAX_OCTAVE);
		(*highest) = MAX_OCTAVE;
	}
	if ((*lowest) < MIN_OCTAVE) {
		(*lowest) = MIN_OCTAVE;
	}
	if ((*highest) > MAX_OCTAVE) {
		(*highest) = MAX_OCTAVE;
	}
}

static void updateRandomDescriptionLabel(int32_t base, uint32_t range)
{
	MARK();

	char buffer[100];
	int32_t lowest = -1;
	int32_t highest = -1;

	getLowestAndHighest(base, range, &lowest, &highest);

	if (range > 1) {
		snprintf(buffer, sizeof(buffer),
		  "Random Octave between %d and %d", lowest, highest);
	} else {
		snprintf(buffer, sizeof(buffer), "No Octave Randomisation");
	}

	setupValue.note.randomDescriptionLabel->setText(buffer);
}

static void cbRandomNoteValue(void *data)
{
	MARK();

	int32_t lowest = -1;
	int32_t rnd = 0;
	gboolean sharp = FALSE;
	err_t err;
	err_t *e = &err;

	initErr(e);

	getLowestAndHighest(setupValue.note.octaveSpinButton->value,
	  setupValue.note.octaveRandRangeSpinButton->value, &lowest, NULL);

	rnd = lowest + (rand() % setupValue.note.octaveRandRangeSpinButton->value);

	terror(setupValue.note.octaveSpinButton->setValue(rnd, e))
	updateRandomDescriptionLabel(rnd,
	  setupValue.note.octaveRandRangeSpinButton->value);

	if (setupValue.note.lockToneCheckButton->getToggleState()) {
		goto finish;
	}

	rnd = rand() % ARRAY_SIZE(notes);

	if (notes[rnd].sharpable) {
		sharp = ((rand() % 2) == 0);
	}

	setupValue.note.noteRadios[rnd]->setToggleState(TRUE, sendNotificationSync);
	setupValue.note.sharpCheckButton->setToggleState(sharp, 
	  sendNotificationSync);

finish:
	return;
}

static void cbRandomControllerValue(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(setupValue.controllerOrVelocity.valueSpinButton->setValue(
	  (rand() % 128), e))

finish:
	return;
}

static CompositeComponent *getSetupControllerValueDialog(
  DialogComponent *dialogComponent,
  controllerValue_t *controllerValue)
{
	MARK();

	CompositeComponent *box = NULL;
	SimpleButton *button = NULL;
	SimpleTextEditor *nameEntry = NULL;
	SpinButton *valueSpinButton = NULL;
	const char *name = (controllerValue == NULL) ? "" :
	  ((char *) controllerValue->name);
	uint32_t curValue = (controllerValue == NULL) ? 0 : controllerValue->value;
	CompositeComponent *result = new CompositeComponent(dialogComponent, TRUE);
	SimpleButton *randomButton = NULL;

	box = getBoxWithLabel(result, TRUE, "name:");
	nameEntry = getTextEditor(box);
	nameEntry->setText(name);

	box = getBoxWithLabel(result, TRUE, (IS_NOTE(current.pattern)) ?
	  "velocity value:" : "controller value");

	valueSpinButton = getSpinButton(box, 0, 127, curValue);

	if (!IS_NOTE(current.pattern)) {
		button =
		  getSimpleButton(result, "Trigger", cbTriggerControllerValue, NULL);
	}

	randomButton =
	  getSimpleButton(result, "Random", cbRandomControllerValue, NULL);
	button =
	  getSimpleButton(result, "OK", cbSetupControllerValue, controllerValue);

	setupValue.nameEntry = nameEntry;
	setupValue.controllerOrVelocity.valueSpinButton = valueSpinButton;

	dialogComponent->setDialogSize(400, 300);

	return result;
}

static char *charToString(char c)
{
	MARK();

	static char string[2];

	snprintf(string, sizeof(string), "%c", c);

	return string;
}

static int32_t cbIncrementOctave(int32_t value)
{
	MARK();

	int32_t result = (value + 1);

	updateRandomDescriptionLabel(result,
	  setupValue.note.octaveRandRangeSpinButton->value);

	return result;
}

static int32_t cbDecrementOctave(int32_t value)
{
	MARK();

	int32_t result = (value - 1);

	updateRandomDescriptionLabel(result,
	  setupValue.note.octaveRandRangeSpinButton->value);

	return result;
}

static int32_t cbIncrementByTwo(int32_t value)
{
	MARK();

	int32_t result = (value + 2);

	updateRandomDescriptionLabel(setupValue.note.octaveSpinButton->value,
	  result);

	return result;
}

static int32_t cbDecrementByTwo(int32_t value)
{
	MARK();

	int32_t result = (value - 2);

	updateRandomDescriptionLabel(setupValue.note.octaveSpinButton->value,
	  result);

	return result;
}

static CompositeComponent *getSetupNoteValueDialog(
  DialogComponent *dialogComponent, noteValue_t *noteValue)
{
	MARK();

	uint8_t activeIdx = 0;
	CompositeComponent *box = NULL;
	SimpleButton *button = NULL;
	SimpleButton *randomButton = NULL;
	SimpleTextEditor *nameEntry = NULL;
	SimpleToggleButton *sharpCheckButton = NULL;
	SimpleToggleButton *lockToneCheckButton = NULL;
	SpinButton *octaveRandRangeSpinButton = NULL;
	SpinButton *octaveSpinButton = NULL;
	SimpleLabel *randomDescriptionLabel = NULL;
	SimpleToggleButton *noteRadios[ARRAY_SIZE(notes)];
	int8_t octave = (noteValue == NULL) ? 0 : noteValue->octave;
	if (octave < MIN_OCTAVE) {
		octave = MIN_OCTAVE;
	} else if (octave > MAX_OCTAVE) {
		octave = MAX_OCTAVE;
	}
	gboolean sharp = (noteValue == NULL) ? FALSE : noteValue->sharp;
	const char *name = (noteValue == NULL) ? "" : (char *) noteValue->name;
	char note = (noteValue == NULL) ? notes[0].name : noteValue->note;
	CompositeComponent *result = new CompositeComponent(dialogComponent, TRUE);

	box = getBoxWithLabel(result, TRUE, "name:");
	nameEntry = getTextEditor(box);
	nameEntry->setText(name);
	box = getBoxWithLabel(result, FALSE, "note:");

	for (uint32_t i = 0; i < ARRAY_SIZE(noteRadios); i++) {
		noteRadios[i] =
		  getSimpleToggleButton(box, charToString(NOTE2CHAR(notes[i].name)),
		  42, cbSelectTone, GUINT_TO_POINTER(i));
		if (notes[i].name == note) {
			activeIdx = i;
		}
	}

	sharpCheckButton = getSimpleToggleButton(result, "sharp", -1, NULL, NULL);
	sharpCheckButton->setToggleState(sharp, sendNotificationSync);

	lockToneCheckButton =
	  getSimpleToggleButton(result, "Don't Randomise", -1, NULL, NULL);
	lockToneCheckButton->setToggleState(FALSE, sendNotificationSync);

	box = getBoxWithLabel(result, TRUE, "octave:");
	octaveSpinButton = getSpinButton(box, MIN_OCTAVE, MAX_OCTAVE, octave,
	  cbIncrementOctave, cbDecrementOctave, FALSE);

	box = getBoxWithLabel(result, TRUE, "Octave Random Range");
	octaveRandRangeSpinButton = getSpinButton(box, 1, MAX_OCTAVE_RAND_RANGE, 3,
	  cbIncrementByTwo, cbDecrementByTwo, FALSE);

	randomDescriptionLabel = getLabel(box, NULL);

	randomButton = getSimpleButton(result, "Random", cbRandomNoteValue, NULL);
	button = getSimpleButton(result, "OK", cbSetupNoteValue, noteValue);

	setupValue.nameEntry = nameEntry;
	memcpy(setupValue.note.noteRadios, noteRadios, sizeof(noteRadios));
	setupValue.note.sharpCheckButton = sharpCheckButton;
	setupValue.note.lockToneCheckButton = lockToneCheckButton;
	setupValue.note.octaveSpinButton = octaveSpinButton;
	setupValue.note.octaveRandRangeSpinButton = octaveRandRangeSpinButton;
	setupValue.note.randomDescriptionLabel = randomDescriptionLabel;

	updateRandomDescriptionLabel(octaveSpinButton->value,
	  octaveRandRangeSpinButton->value);

	noteRadios[activeIdx]->setToggleState(TRUE, sendNotificationSync);

	dialogComponent->setDialogSize(400, 300);

	return result;
}

static CompositeComponent *getSetupPatternDialog(
  DialogComponent*dialogComponent)
{
	MARK();

	SimpleToggleButton *dummyRadio = NULL;
	SimpleToggleButton *noteRadio = NULL;
	SimpleToggleButton *controllerRadio = NULL;
	SimpleTextEditor *nameEntry = NULL;
	SpinButton *channelSpinButton = NULL;
	SpinButton *controllerSpinButton = NULL;
	SimpleButton *button = NULL;
	CompositeComponent *result = new CompositeComponent(dialogComponent, TRUE);
	CompositeComponent *box  = new CompositeComponent(result, FALSE);

	dummyRadio = getSimpleToggleButton(box, "DUMMY", 42, cbSelectPatternType, 
	  GUINT_TO_POINTER(patternTypeDummy));

	noteRadio = getSimpleToggleButton(box, "NOTE", 42, cbSelectPatternType, 
	  GUINT_TO_POINTER(patternTypeNote));

	controllerRadio = getSimpleToggleButton(box, "CONTROLLER", 42,
	  cbSelectPatternType, GUINT_TO_POINTER(patternTypeController));

	box = getBoxWithLabel(result, TRUE, "name:");
	nameEntry = getTextEditor(box);

	box = getBoxWithLabel(result, TRUE, "channel:");

	channelSpinButton = getSpinButton(box, 1, 16, 1);
	box = getBoxWithLabel(result, TRUE, "controller:");
	controllerSpinButton =  getSpinButton(box, 1, 127, 1);

	button = getSimpleButton(result, "OK", cbDoAddPattern, NULL);

	createPattern.parent = patternList.parent;
	createPattern.nameEntry = nameEntry;
	createPattern.dummyRadio = dummyRadio;
	createPattern.noteRadio = noteRadio;
	createPattern.controllerRadio = controllerRadio;
	createPattern.channelSpinButton = channelSpinButton;
	createPattern.controllerSpinButton = controllerSpinButton;

	createPattern.dummyRadio->setToggleState(TRUE, sendNotificationSync);

	dialogComponent->setDialogSize(400, 300);

	return result;
}

static CompositeComponent *getSetupValueDialog(
  DialogComponent *dialogComponent)
{
	MARK();

	CompositeComponent *result = NULL;

	if (setupValue.noteSetup) {
		result = getSetupNoteValueDialog(dialogComponent,
		  ((noteValue_t *) setupValue.value));
	} else {
		result = getSetupControllerValueDialog(dialogComponent,
		  ((controllerValue_t *) setupValue.value));
	}

	return result;
}

class HeaderBarComponent : public Component
{
public:
	HeaderBarComponent(Component *parent) : ctx(kVstActiveEditor) {
		if (parent != NULL) {
			parent->addAndMakeVisible(this);
		}
	}

	void paint(Graphics& g) override {
		KEditorScope scope(this->ctx);
		auto bounds = getLocalBounds();
		g.setColour(KTheme::bgHeader);
		g.fillRect(bounds);

		g.setColour(KTheme::borderSubtle);
		g.fillRect(0, bounds.getHeight() - 1, bounds.getWidth(), 1);

		auto area = bounds.reduced(12, 5);

		auto dotArea = area.removeFromLeft(12).toFloat();
		const float dotSize = 8.0f;
		g.setColour(live ? KTheme::playhead : KTheme::badgeNote);
		g.fillEllipse(dotArea.getX(), dotArea.getCentreY() - dotSize * 0.5f,
		  dotSize, dotSize);

		area.removeFromLeft(4);
		g.setColour(KTheme::textPrimary);
		g.setFont(Font(FontOptions(15.0f, Font::bold)));
		g.drawFittedText("kVstSequencer", area.removeFromLeft(130),
		  Justification::centredLeft, 1);

		auto drawPill = [&g](juce::Rectangle<int>& rightArea, const String& text,
		  Colour bg, Colour fg) {
			Font font(FontOptions(11.5f, Font::bold));
			g.setFont(font);
			GlyphArrangement glyphs;
			glyphs.addLineOfText(font, text, 0.0f, 0.0f);
			const int w = jmax(42, (int) std::ceil(glyphs.getBoundingBox(0, -1, true).getWidth()) + 16);
			auto pill = rightArea.removeFromRight(w).reduced(0, 2);
			rightArea.removeFromRight(6);
			g.setColour(bg);
			g.fillRoundedRectangle(pill.toFloat(), 4.0f);
			g.setColour(fg);
			g.drawFittedText(text, pill, Justification::centred, 1);
		};

		if (live) {
			drawPill(area, "LIVE MODE", KTheme::playhead, KTheme::textDark);
			g.setColour(KTheme::textMuted);
			g.setFont(Font(FontOptions(12.0f, Font::plain)));
			g.drawFittedText("Trigger banks via MIDI C-2 - B+2", area,
			  Justification::centredRight, 1);
			return;
		}

		if (current.pattern == NULL) {
			return;
		}

		pattern_t *p = current.pattern;
		if (!IS_ROOT(p)) {
			char buf[64];
			const int shuf = (int) ACTUAL_SHUFFLE(p);
			const char *rateStr = (ACTUAL_SHUFFLE_RATE(p) == SHUFFLE_RATE_8TH) ? "1/8" : "1/16";
			if (shuf > 0) {
				snprintf(buf, sizeof(buf), "Swing +%d%% (%s)", shuf, rateStr);
			} else if (shuf < 0) {
				snprintf(buf, sizeof(buf), "Swing %d%% (%s)", shuf, rateStr);
			} else {
				snprintf(buf, sizeof(buf), "Swing 0%% (%s)", rateStr);
			}
			Colour swingFg = (shuf < 0) ? KTheme::stepNoteHigh
			  : ((shuf > 0) ? KTheme::playheadGlow : KTheme::textMuted);
			drawPill(area, buf, KTheme::btnGroove, swingFg);

			snprintf(buf, sizeof(buf), "%u steps", (unsigned) NR_USERSTEPS_PER_BAR(p));
			drawPill(area, buf, KTheme::btnStruct, KTheme::textPrimary);

			snprintf(buf, sizeof(buf), "Bar %u/%u", (unsigned) (current.bar + 1),
			  (unsigned) NR_BARS(p));
			drawPill(area, buf, KTheme::btnStruct, KTheme::textPrimary);

			if (IS_CONTROLLER(p)) {
				snprintf(buf, sizeof(buf), "Ch %u  CC %u",
				  (unsigned) CHANNEL(p), (unsigned) PARAMETER(p));
				drawPill(area, buf, KTheme::btnValues, KTheme::textPrimary);
				drawPill(area, "CC", KTheme::badgeCtrl, KTheme::textDark);
			} else if (IS_NOTE(p)) {
				snprintf(buf, sizeof(buf), "Ch %u", (unsigned) CHANNEL(p));
				drawPill(area, buf, KTheme::btnNav, KTheme::textPrimary);
				drawPill(area, "NOTE", KTheme::badgeNote, KTheme::textDark);
			} else {
				drawPill(area, "DUMMY", KTheme::badgeDummy, KTheme::textDark);
			}
		} else {
			drawPill(area, "ROOT", KTheme::btnNeutral, KTheme::textMuted);
		}

		String path;
		pattern_t *chain[8];
		int depth = 0;
		for (pattern_t *cur = p; (cur != NULL) && (depth < 8); cur = PARENT(cur)) {
			chain[depth++] = cur;
		}
		for (int i = depth - 1; i >= 0; i--) {
			if (path.isNotEmpty()) {
				path += "  >  ";
			}
			path += (NAME(chain[i]) != NULL) ? String::fromUTF8(NAME(chain[i])) : String("?");
		}

		g.setColour(KTheme::textMuted);
		g.setFont(Font(FontOptions(12.5f, Font::bold)));
		g.drawFittedText(path, area.reduced(8, 0), Justification::centredRight, 1);
	}

private:
	KEditorContext *ctx;
};

static void setTexts(void)
{
	MARK();

	if (live) {
		topOrAssignOrEditButton->setButtonText("Go Unlive and Edit ...");
		styleButton(topOrAssignOrEditButton, KTheme::btnLive);
		styleButton(parentOrModeButton, KTheme::btnNav);
	} else if (current.pattern != NULL) {
		const bool isRoot = IS_ROOT(current.pattern) != 0;
		parentOrModeButton->setButtonText(isRoot ? "Go Live!" : "Parent!");
		styleButton(parentOrModeButton, isRoot ? KTheme::btnLive : KTheme::btnNav);
		topOrAssignOrEditButton->setButtonText(isRoot ? "Assign ..." : "Top!");
		styleButton(topOrAssignOrEditButton, KTheme::btnNav);
		shuffleWithParentButton->setButtonText(SHUFFLING_WITH_PARENT(current.pattern)
		  ? "Parent: ON" : "Parent: OFF");
		styleButton(shuffleWithParentButton,
		  SHUFFLING_WITH_PARENT(current.pattern) ? KTheme::btnLive : KTheme::btnGroove);
		if (shuffleRateButton != NULL) {
			const uint8_t rate = ACTUAL_SHUFFLE_RATE(current.pattern);
			shuffleRateButton->setButtonText((rate == SHUFFLE_RATE_8TH) ? "1/8" : "1/16");
			styleButton(shuffleRateButton, KTheme::btnGroove);
		}
	}

	if (headerBar != NULL) {
		headerBar->repaint();
	}
}

static void enableButtons(void)
{
	MARK();

	uint32_t nrValues = NR_VALUES(current.pattern);

	if (IS_NOTE(current.pattern)) {
		nrValues *= NR_VELOCITIES(current.pattern);
	}

	parentOrModeButton->setEnabled(TRUE);
	topOrAssignOrEditButton->setEnabled(TRUE);
	promoteButton->setEnabled(!(IS_ROOT(PARENT(current.pattern))));
	barsButton->setEnabled(
	  (g_slist_length(((GSList *) CHILDREN(current.pattern))) < 1));
	stepsPerBarButton->setEnabled(
	  (g_slist_length(((GSList *) CHILDREN(current.pattern))) < 1));
	siblingsButton->setEnabled(TRUE);

	if (current.bar > 0) {
		previousButton->setEnabled(TRUE);
	}

	if (current.bar < (NR_BARS(current.pattern) - 1)) {
		nextButton->setEnabled(TRUE);
	}

	if (nrValues > 0) {
		randomiseButton->setEnabled(TRUE);
	}

	valuesButton->setEnabled(!IS_DUMMY(current.pattern));
	velocitiesButton->setEnabled(IS_NOTE(current.pattern));

	if (NR_USERSTEPS(current.pattern) < 2) {
		goto finish;
	}

	if (isAnyStepLockedByParent(current.pattern)) {
		goto finish;
	}

	shiftLeftButton->setEnabled(TRUE);
	shiftRightButton->setEnabled(TRUE);

finish:
	return;
}

static CompositeComponent *getBox(Component *parent,
  gboolean vertical)
{
	//TODO: remove this delegate function
	MARK();

	CompositeComponent *result = new CompositeComponent(parent, vertical);

	return result;
}

static CompositeComponent *getBoxWithLabel(Component *parent,
  gboolean vertical, const char *labelText)
{
	MARK();

	SimpleLabel *label = NULL;
	CompositeComponent *result = getBox(parent, vertical);

	if (labelText != NULL) {
		label = getLabel(result, labelText);
	}

	return result;
}

static char *intToString(int32_t number)
{
	MARK();

	static char string[ELEVEN];

	snprintf(string, sizeof(string), "%d", number);

	return string;
}

static int computeBeatLevel(uint32_t idxInBar, uint32_t stepsPerBar)
{
	if (idxInBar == 0) {
		return 3;
	}
	if ((stepsPerBar >= 4) && ((idxInBar % (stepsPerBar / 4)) == 0)) {
		return 2;
	}
	if ((stepsPerBar >= 8) && ((idxInBar % (stepsPerBar / 8)) == 0)) {
		return 1;
	}
	return 0;
}

static void cbLockSlide(void *data)
{
	MARK();

	uint32_t idx = GPOINTER_TO_UINT(data);
	
	lockSlide(current.pattern, idx);

	render();
}

static void cbLockUserStep(void *data)
{
	MARK();

	uint32_t idx = GPOINTER_TO_UINT(data);
	
	lockUserStep(current.pattern, idx);

	render();
}

static SimpleButton *addLockButton(CompositeComponent *container, gboolean locked,
  gboolean enabled, uint32_t idx, gboolean slide)
{
	MARK();

	SimpleButton *button = NULL;
	const char *text = locked ? "LOCK" : "lock";
	fnButtonCallback_t cb = slide ? cbLockSlide : cbLockUserStep;

	button = getSimpleButton(container, text, cb, GUINT_TO_POINTER(idx));
	styleButton(button, locked ? KTheme::lockOn : KTheme::lockOff);
	button->setEnabled(enabled);
	return button;
}

static void renderUserStep(StepColumnComponent *column, pattern_t *pattern,
  uint32_t idx, fnButtonCallback_t cb,
  StepHeaderComponent **outHeader, SimpleButton **outLock,
  StepPadButton **outPad)
{
	MARK();

	gboolean locked = FALSE;
	gboolean enabled = FALSE;
	gboolean unlockable = FALSE;
	uint32_t nrValues = NR_VALUES(pattern);
	void *step = USERSTEP_AT(pattern, idx);
	char *text = (char *) DISPLAYTEXT(step, TYPE(pattern));
	uint32_t idxInBar = idx % NR_USERSTEPS_PER_BAR(pattern);

	if (IS_NOTE(pattern)) {
		nrValues *= NR_VELOCITIES(pattern);
	}

	int beatLevel = computeBeatLevel(idxInBar, NR_USERSTEPS_PER_BAR(pattern));
	StepHeaderComponent *header =
	  new StepHeaderComponent(column, idxInBar + 1, beatLevel);

	locked = getLocked(&unlockable, step, pattern, idx, FALSE);
	SimpleButton *lockBtn = addLockButton(column, locked, unlockable, idx, FALSE);

	StepPadButton *padBtn = new StepPadButton(column, text, cb, GUINT_TO_POINTER(idx));
	if (IS_SET(step, TYPE(pattern))) {
		if (IS_CONTROLLER(pattern)) {
			uint8_t val = ((controllerValue_t *)
			  (((controllerUserStep_t *) step)->value->data))->value;
			float t = (float) val / 127.0f;
			Colour col = KTheme::stepCtrlLow.interpolatedWith(KTheme::stepCtrlHigh, t);
			styleButton(padBtn, col);
			padBtn->setMeter(t, KTheme::badgeCtrl);
		} else if (IS_NOTE(pattern)) {
			uint8_t val = ((controllerValue_t *)
			  (((noteUserStep_t *) step)->velocity->data))->value;
			float t = (float) val / 127.0f;
			Colour col = KTheme::stepNoteLow.interpolatedWith(KTheme::stepNoteHigh, t);
			styleButton(padBtn, col);
			padBtn->setMeter(t, KTheme::badgeNote);
		} else {
			styleButton(padBtn, KTheme::stepDummyOn);
		}
	} else {
		styleButton(padBtn, KTheme::stepOff);
	}

	enabled = ((nrValues > 0) && (!locked));
	padBtn->setEnabled(enabled);

	*outHeader = header;
	*outLock = lockBtn;
	*outPad = padBtn;
}

static void cbSlide(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;
	uint32_t idx = GPOINTER_TO_UINT(data);
	noteUserStep_t *noteUserStep =
	  (noteUserStep_t *) (USERSTEP_AT(current.pattern, idx));

	initErr(e);

	terror(setSlide(current.pattern, noteUserStep,
	  (!noteUserStep->slide), idx, e))

	render();

finish:
	return;
}

static void renderSlide(StepColumnComponent *column, pattern_t *pattern,
  uint32_t idx, SimpleButton **outSlide, SimpleButton **outSlideLock)
{
	MARK();

	SimpleButton *button = NULL;
	noteUserStep_t *step = ((noteUserStep_t *) USERSTEP_AT(pattern, idx));
	gboolean enabled = IS_SET(step, TYPE(pattern));
	const char *text = step->slide ? "SLIDE" : "slide";

	if (enabled) {
		enabled = !(step->slideLocked);
		if (enabled) {
			enabled = (idx + 1) < NR_USERSTEPS(pattern);
		}
	}

	button = getSimpleButton(column, text, cbSlide, GUINT_TO_POINTER(idx));
	styleButton(button, step->slide ? KTheme::slideOn : KTheme::slideOff);
	button->setEnabled(enabled);

	SimpleButton *slideLock = addLockButton(column, step->slideLocked, IS_SET(step,
	  TYPE(pattern)), idx, TRUE);

	*outSlide = button;
	*outSlideLock = slideLock;
}

static void cbDummyStep(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;
	dummyUserStep_t *dummyUserStep = NULL;
	uint32_t idx = GPOINTER_TO_UINT(data);

	initErr(e);

	dummyUserStep = (dummyUserStep_t *) USERSTEP_AT(current.pattern, idx);
	terror(setDummyStep(current.pattern, dummyUserStep,
	  !(dummyUserStep->set), e))

	render();

finish:
	return;
}

static void cbNoteStep(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;
	uint32_t idx = GPOINTER_TO_UINT(data);
	noteUserStep_t *noteUserStep =
	  (noteUserStep_t *) (USERSTEP_AT(current.pattern, idx));
	GSList *value = noteUserStep->value;
	GSList *velocity = noteUserStep->velocity;

	initErr(e);

	do {
		velocity = (velocity == NULL) ?
		  VELOCITIES(current.pattern) : g_slist_next(velocity);

		if (velocity == NULL) {
			value = g_slist_next(value);
			if (value != NULL) {
				velocity = VELOCITIES(current.pattern);
			}
		} else if (value == NULL) {
			value = VALUES(current.pattern);
		}
	} while ((value == NULL)&&anyChildStepSet(current.pattern, idx));

	terror(setNoteStep(current.pattern, noteUserStep,
	  value, velocity, idx, e))

	render();

finish:
	return;
}

static void cbControllerStep(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;
	GSList *value = NULL;
	controllerUserStep_t *controllerUserStep = NULL;
	uint32_t idx = GPOINTER_TO_UINT(data);

	initErr(e);

	controllerUserStep =
	  (controllerUserStep_t *) USERSTEP_AT(current.pattern, idx);
	value = (controllerUserStep->value == NULL) ?
	  VALUES(current.pattern) : g_slist_next(controllerUserStep->value);
	if ((value == NULL)&&anyChildStepSet(current.pattern, idx)) {
		value = VALUES(current.pattern);
	}

	terror(setControllerStep(current.pattern, controllerUserStep,
	  value, idx, e))

	render();

finish:
	return;
}

static void renderSteps(pattern_t *pattern, uint32_t bar, 
  CompositeComponent *stepsComponent)
{
	MARK();

	fnButtonCallback_t callback = CB_STEP(TYPE(pattern));
	uint32_t start = (bar * NR_USERSTEPS_PER_BAR(pattern));
	uint32_t end = (start + NR_USERSTEPS_PER_BAR(pattern));
	const bool isNote = IS_NOTE(pattern) != 0;

	for (uint32_t i = start; i < end; i++) {
		StepColumnComponent *column =
		  new StepColumnComponent(stepsComponent, isNote);
		StepHeaderComponent *header = NULL;
		SimpleButton *stepLock = NULL;
		StepPadButton *padBtn = NULL;
		SimpleButton *slideBtn = NULL;
		SimpleButton *slideLock = NULL;

		renderUserStep(column, pattern, i, callback, &header, &stepLock, &padBtn);
		if (isNote) {
			renderSlide(column, pattern, i, &slideBtn, &slideLock);
		}
		column->setWidgets(header, stepLock, padBtn, slideBtn, slideLock);
#ifdef SIGNALLING
		signalling.stepColumns = g_slist_append(signalling.stepColumns, column);
#endif
	}

#ifdef SIGNALLING
	signalling.bar = bar;
	signalling.pattern = pattern;
	signalling.bars = NR_BARS(pattern);
	signalling.userStepsPerBar = NR_USERSTEPS_PER_BAR(pattern);
#endif
}

static void render(void)
{
	MARK();

	CompositeComponent *stepsComponent = NULL;
#ifdef SIGNALLING
	err_t err;
	err_t *e = &err;

	initErr(e);
#endif

	setTexts();

	loadButton->setEnabled(live ? FALSE : TRUE);
	storeButton->setEnabled(live ? FALSE : TRUE);
	childrenButton->setEnabled(live ? FALSE : TRUE);
	parentOrModeButton->setEnabled(live ? FALSE : TRUE);
	topOrAssignOrEditButton->setEnabled(TRUE);
	promoteButton->setEnabled(FALSE);
	barsButton->setEnabled(FALSE);
	stepsPerBarButton->setEnabled(FALSE);
	siblingsButton->setEnabled(FALSE);
	previousButton->setEnabled(FALSE);
	nextButton->setEnabled(FALSE);
	valuesButton->setEnabled(FALSE);
	velocitiesButton->setEnabled(FALSE);
	randomiseButton->setEnabled(FALSE);
	shiftLeftButton->setEnabled(FALSE);
	shiftRightButton->setEnabled(FALSE);
	randomiseSlider->setEnabled(live ? FALSE : TRUE);
	shuffleWithParentButton->setEnabled(live ? FALSE : TRUE);
	if (shuffleRateButton != NULL) {
		shuffleRateButton->setEnabled(live ? FALSE : TRUE);
	}
	shuffleSlider->setEnabled(live ? FALSE : TRUE);

#ifdef SIGNALLING
#ifdef SIGNALLING_MUX
	signalling.rebuild.criticalSection->enter();
	signalling.rebuild.value = TRUE;
	signalling.rebuild.criticalSection->exit();
#endif
	g_slist_free(signalling.stepColumns); signalling.stepColumns = NULL;
	signalling.lastColumn = NULL;

	stepsViewport->setStepsComponent(NULL, 0);
#endif

	if (live || (current.pattern == NULL)) {
		goto finish;
	}

	shuffleSlider->setValue((double) ACTUAL_SHUFFLE(current.pattern), dontSendNotification);
	shuffleSlider->setEnabled(!SHUFFLING_WITH_PARENT(current.pattern));
	if (shuffleRateButton != NULL) {
		shuffleRateButton->setEnabled(!SHUFFLING_WITH_PARENT(current.pattern));
	}

	if (IS_ROOT(current.pattern)) {
		shuffleWithParentButton->setEnabled(FALSE);
		gboolean enabled = FALSE;
		for (unsigned int i = 0; i < NR_BANKS; i++) {
			if (banks[i] != NULL) {
				enabled = TRUE;
				break;
			}
		}
		parentOrModeButton->setEnabled(enabled);
		goto finish;
	}

	enableButtons();

	stepsComponent = new CompositeComponent(NULL, FALSE);

	renderSteps(current.pattern, current.bar, stepsComponent);

	stepsViewport->setStepsComponent(stepsComponent,
	  NR_USERSTEPS_PER_BAR(current.pattern));

finish:
	if ((application.kVstSequencerAudioProcessorEditor != NULL) &&
	  (application.compositeComponent != NULL)) {
		layout(application.kVstSequencerAudioProcessorEditor,
		  application.compositeComponent);
	}
	if (headerBar != NULL) {
		headerBar->repaint();
	}
#ifdef SIGNALLING
	signalling.generation++;
#ifdef SIGNALLING_MUX
	signalling.rebuild.value = FALSE;
#endif
#endif
}

static SimpleButton *getSimpleButton(Component *parent,
  const char *text, fnButtonCallback_t callback, void *data)
{
	MARK();

	SimpleButton *result = new SimpleButton(parent, text, callback, data);

	return result;
}

static void cbSetBars(void *data)
{
	MARK();

	pattern_t *pattern = (pattern_t *) numberPicker.ptr;
	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(adjustSteps(pattern,
	  numberPicker.label->getText(FALSE).getIntValue(),
	  NR_STEPS_PER_BAR(pattern), 0, e))

	if (current.bar >= NR_BARS(pattern)) {
		current.bar = NR_BARS(pattern) - 1;
	}

	render();

	destroyDialog();

finish:
	return;
}

static void cbSetStepsPerBar(void *data)
{
	MARK();

	pattern_t *pattern = (pattern_t *) numberPicker.ptr;
	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(adjustSteps(pattern, NR_BARS(pattern),
	  numberPicker.label->getText(FALSE).getIntValue(), 0, e))

	render();

	destroyDialog();

finish:
	return;
}

static void cbPickBars(pickType_t pickType)
{
	MARK();

	pattern_t *pattern = (pattern_t *) numberPicker.ptr;
	int value = numberPicker.label->getText(FALSE).getIntValue();

	if (pickType == pickTypeDummy) {
		goto finish;
	}

	if (pickType == pickTypeMore) {
		value += NR_BARS(PARENT(pattern));
	} else {
		value -= NR_BARS(PARENT(pattern));
	}

	numberPicker.label->setText(intToString(value));

finish:
	numberPicker.downButton->setEnabled((value > NR_BARS(PARENT(pattern))));
	numberPicker.upButton->setEnabled(((value * 2) <= MAX_BARS));
}

static void cbPickStepsPerBar(pickType_t pickType)
{
	MARK();

	int doubled = 0;
	pattern_t *pattern = (pattern_t *) numberPicker.ptr;
	int value = numberPicker.label->getText(FALSE).getIntValue();

	if (pickType == pickTypeDummy) {
		goto finish;
	}

	if (pickType == pickTypeMore) {
		value *= 2;
	} else {
		value /= 2;
	}

	numberPicker.label->setText(intToString(value));

finish:
	numberPicker.downButton->setEnabled(
	  (value > NR_STEPS_PER_BAR(PARENT(pattern))));
	numberPicker.upButton->setEnabled(
	  ((doubled = (value * 2)) > 0)&&(doubled <= MAX_STEPS_PER_BAR(pattern)));
}

static void cbPickMore(void *data)
{
	MARK();

	numberPicker.fnPickNumber(pickTypeMore);
}

static void cbPickLess(void *data)
{
	MARK();

	numberPicker.fnPickNumber(pickTypeLess);
}

static CompositeComponent *getNumberPickerBox(CompositeComponent *parent,   
  fnPickNumber_t fnPickNumber, int value, void *ptr)
{
	MARK();

	SimpleLabel *label = NULL;
	SimpleButton *upButton = NULL;
	SimpleButton *downButton = NULL;
	CompositeComponent *result = getBox(parent, FALSE);
	
	downButton = getSimpleButton(result, "-", cbPickLess, NULL);

	label = getLabel(result, intToString(value));

	upButton = getSimpleButton(result, "+", cbPickMore, NULL);

	numberPicker.fnPickNumber = fnPickNumber;
	numberPicker.downButton = downButton; downButton = NULL;
	numberPicker.upButton = upButton; upButton = NULL;
	numberPicker.label = label; label = NULL;
	numberPicker.ptr = ptr;

	return result;
}

static CompositeComponent *getNumberPickerDialog(
  DialogComponent *dialogComponent, fnPickNumber_t fnPickNumber,
  fnButtonCallback_t onOk, int initial, void *ptr)
{
	MARK();

	CompositeComponent *result = new CompositeComponent(dialogComponent, TRUE);
	CompositeComponent *box = NULL;
	SimpleButton *okButton = NULL;

	box = getNumberPickerBox(result, fnPickNumber, initial, ptr);

	numberPicker.fnPickNumber(pickTypeDummy);

	okButton = getSimpleButton(result, "OK", onOk, NULL);

	dialogComponent->setDialogSize(200, 150);

	return result;
}

static void enterPattern(pattern_t *pattern)
{
	MARK();

	current.pattern = pattern;
	current.bar = 0;

	render();
}

static void cbEnterPattern(void *data)
{
	MARK();

	enterPattern(((pattern_t *) data));

	destroyDialog();
}

static void cbDeletePattern(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(deleteChild(patternList.parent, ((GSList *) data), e))

	render();

	showDialog(getPatternListDialog);

finish:
	return;
}

static void cbAddPattern(void *data)
{
	MARK();

	showDialog(getSetupPatternDialog);
}

static void cbSetupValue(void *data)
{
	MARK();

	setupValue.pattern = current.pattern;
	setupValue.value = data;
	setupValue.noteSetup = IS_NOTE(current.pattern);
	showDialog(getSetupValueDialog);
}

static void cbSetupVelocity(void *data)
{
	MARK();

	setupValue.pattern = current.pattern;
	setupValue.value = data;
	setupValue.noteSetup = FALSE;
	showDialog(getSetupValueDialog);
}

static gboolean isValueInUse(pattern_t *pattern, GSList *value);
static gboolean isVelocityInUse(pattern_t *pattern, GSList *value);

static void cbDeleteValue(void *data)
{
	MARK();

	GSList *link = (GSList *) data;

	lock(TRUE);
	if (!isValueInUse(current.pattern, link)) {
		freeValue(current.pattern, link->data);

		VALUES(current.pattern) =
		  g_slist_delete_link(VALUES(current.pattern), link);
	}
	unlock();

	render();

	showDialog(getValuesDialog);
}

static void cbDeleteVelocity(void *data)
{
	MARK();

	GSList *link = (GSList *) data;

	lock(TRUE);
	if (!isVelocityInUse(current.pattern, link)) {
		freeControllerValue(((controllerValue_t *) link->data));

		VELOCITIES(current.pattern) = 
		  g_slist_delete_link(VELOCITIES(current.pattern), link);
	}
	unlock();

	render();

	showDialog(getVelocitiesDialog);
}

static gboolean isValueInUse(pattern_t *pattern, GSList *value)
{
	MARK();

	gboolean result = FALSE;

	for (uint32_t i = 0; i < NR_USERSTEPS(pattern); i++) {
		if (value == VALUE(USERSTEP_AT(pattern, i), TYPE(pattern))) {
			result = TRUE;
			break;
		}
	}

	return result;
}

static gboolean isVelocityInUse(pattern_t *pattern, GSList *value)
{
	MARK();

	gboolean result = FALSE;

	for (uint32_t i = 0; i < NR_USERSTEPS(pattern); i++) {
		if (value == VELOCITY(USERSTEP_AT(pattern, i), TYPE(pattern))) {
			result = TRUE;
			break;
		}
	}

	return result;
}

class ListRowComponent : public CompositeComponent
{
public:
	ListRowComponent(Component *parent, const char *labelText, Colour accentColour)
	  : CompositeComponent(parent, FALSE), accent(accentColour),
	    nameLabel(NULL), primaryBtn(NULL), secondaryBtn(NULL)
	{
		this->nameLabel = new SimpleLabel(this, labelText);
		this->nameLabel->setJustificationType(Justification::centredLeft);
		this->nameLabel->setColour(Label::backgroundColourId, Colours::transparentBlack);
		this->nameLabel->setFont(Font(FontOptions(13.0f, Font::bold)));
	}

	void setButtons(SimpleButton *primary, SimpleButton *secondary = NULL) {
		this->primaryBtn = primary;
		this->secondaryBtn = secondary;
	}

	void paint(Graphics& g) override {
		auto bounds = getLocalBounds().toFloat().reduced(1.0f, 1.0f);
		g.setColour(Colour(0xff1e242e));
		g.fillRoundedRectangle(bounds, 5.0f);
		g.setColour(KTheme::borderSubtle);
		g.drawRoundedRectangle(bounds.reduced(0.5f), 5.0f, 1.0f);

		g.setColour(this->accent);
		g.fillRoundedRectangle(bounds.getX() + 3.0f, bounds.getY() + 5.0f,
		  3.0f, jmax(0.0f, bounds.getHeight() - 10.0f), 1.5f);
	}

	void resized() override {
		auto area = getLocalBounds().reduced(6, 4);
		area.removeFromLeft(6);

		if (this->secondaryBtn != NULL) {
			this->secondaryBtn->setBounds(area.removeFromRight(76));
			area.removeFromRight(4);
		}
		if (this->primaryBtn != NULL) {
			const int primaryW = (this->secondaryBtn != NULL) ? 76 : 96;
			this->primaryBtn->setBounds(area.removeFromRight(primaryW));
			area.removeFromRight(6);
		}
		if (this->nameLabel != NULL) {
			this->nameLabel->setBounds(area);
		}
	}

private:
	Colour accent;
	SimpleLabel *nameLabel;
	SimpleButton *primaryBtn;
	SimpleButton *secondaryBtn;
};

class FixedRowListComponent : public CompositeComponent
{
public:
	static constexpr int kRowHeight = 36;
	static constexpr int kRowGap = 4;
	static constexpr int kPadding = 6;

	FixedRowListComponent(const char *emptyHintText)
	  : CompositeComponent(NULL, TRUE), emptyHint(emptyHintText)
	{
	}

	int getPreferredHeight() const {
		const int count = getNumChildComponents();
		if (count <= 0) {
			return 60;
		}
		return kPadding * 2 + count * kRowHeight + (count - 1) * kRowGap;
	}

	void paint(Graphics& g) override {
		if (getNumChildComponents() == 0) {
			g.setColour(KTheme::textMuted);
			g.setFont(Font(FontOptions(13.0f, Font::plain)));
			g.drawFittedText(this->emptyHint, getLocalBounds().reduced(16),
			  Justification::centred, 2);
		}
	}

	void resized() override {
		auto area = getLocalBounds().reduced(kPadding, kPadding);
		const int count = getNumChildComponents();
		for (int i = 0; i < count; i++) {
			Component *child = getChildComponent(i);
			child->setBounds(area.removeFromTop(kRowHeight));
			area.removeFromTop(kRowGap);
		}
	}

private:
	String emptyHint;
};

class ScrollableListDialogComponent : public CompositeComponent
{
public:
	ScrollableListDialogComponent(Component *parent, const char *titleText,
	  const char *emptyHintText)
	  : CompositeComponent(parent, TRUE), title(titleText),
	    topRow(NULL), viewport(NULL), listContent(NULL), actionRow(NULL), footerButton(NULL)
	{
		this->viewport = new Viewport();
		this->viewport->setScrollBarsShown(true, false);
		this->viewport->setScrollBarThickness(10);
		this->listContent = new FixedRowListComponent(emptyHintText);
		this->viewport->setViewedComponent(this->listContent, true);
		this->addAndMakeVisible(this->viewport);
	}

	void setTopRow(Component *row) {
		this->topRow = row;
		if (row != NULL) {
			this->addAndMakeVisible(row);
		}
	}

	FixedRowListComponent *getListContent() {
		return this->listContent;
	}

	CompositeComponent *addActionRow() {
		this->actionRow = new CompositeComponent(this, FALSE);
		return this->actionRow;
	}

	SimpleButton *addFooterButton(const char *text, fnButtonCallback_t cb,
	  void *data, Colour colour)
	{
		this->footerButton = new SimpleButton(this, text, cb, data);
		styleButton(this->footerButton, colour);
		return this->footerButton;
	}

	void paint(Graphics& g) override {
		auto bounds = getLocalBounds();
		g.fillAll(KTheme::bgPanel);

		auto headerArea = bounds.removeFromTop(32);
		g.setColour(KTheme::bgHeader);
		g.fillRect(headerArea);
		g.setColour(KTheme::borderSubtle);
		g.fillRect(0, headerArea.getBottom() - 1, bounds.getWidth(), 1);
		g.setColour(KTheme::textPrimary);
		g.setFont(Font(FontOptions(13.5f, Font::bold)));
		g.drawFittedText(this->title, headerArea.reduced(12, 0),
		  Justification::centredLeft, 1);

		if (this->viewport != NULL) {
			auto vpBounds = this->viewport->getBounds().toFloat();
			g.setColour(KTheme::bgWell);
			g.fillRoundedRectangle(vpBounds, 6.0f);
			g.setColour(KTheme::borderSubtle);
			g.drawRoundedRectangle(vpBounds.reduced(0.5f), 6.0f, 1.0f);
		}
	}

	void resized() override {
		auto area = getLocalBounds();
		area.removeFromTop(32);
		auto content = area.reduced(8, 8);

		if (this->topRow != NULL) {
			this->topRow->setBounds(content.removeFromTop(30));
			content.removeFromTop(6);
		}

		if (this->footerButton != NULL) {
			this->footerButton->setBounds(content.removeFromBottom(36));
			content.removeFromBottom(6);
		}

		if (this->actionRow != NULL) {
			this->actionRow->setBounds(content.removeFromBottom(32));
			content.removeFromBottom(6);
		}

		if (this->viewport != NULL) {
			this->viewport->setBounds(content);
			if (this->listContent != NULL) {
				const int prefH = this->listContent->getPreferredHeight();
				const int vpH = jmax(1, content.getHeight());
				const bool needsScroll = (prefH > vpH);
				const int contentW = jmax(1, content.getWidth()
				  - (needsScroll ? this->viewport->getScrollBarThickness() + 2 : 2));
				this->listContent->setSize(contentW, jmax(vpH - 2, prefH));
			}
		}
	}

private:
	String title;
	Component *topRow;
	Viewport *viewport;
	FixedRowListComponent *listContent;
	CompositeComponent *actionRow;
	SimpleButton *footerButton;
};

static int noteValueToMidi(const noteValue_t *nv)
{
	return notes[nv->note].midiValue + (12 * (int) nv->octave) + (nv->sharp ? 1 : 0);
}

static void midiToNoteValueFields(int midi, uint8_t *outNote,
  gboolean *outSharp, int8_t *outOctave)
{
	static const uint8_t semitoneNote[12] = {
		NOTE_C, NOTE_C, NOTE_D, NOTE_D, NOTE_E, NOTE_F,
		NOTE_F, NOTE_G, NOTE_G, NOTE_A, NOTE_A, NOTE_B
	};
	static const gboolean semitoneSharp[12] = {
		FALSE, TRUE, FALSE, TRUE, FALSE, FALSE,
		TRUE, FALSE, TRUE, FALSE, TRUE, FALSE
	};

	const int rel = midi - notes[NOTE_C].midiValue;
	const int oct = (rel >= 0) ? (rel / 12) : -(((-rel) + 11) / 12);
	const int semi = rel - (oct * 12);

	*outNote = semitoneNote[semi];
	*outSharp = semitoneSharp[semi];
	*outOctave = (int8_t) oct;
}

static gboolean canTransposeNoteValues(pattern_t *pattern, int delta)
{
	if ((pattern == NULL) || (!IS_NOTE(pattern)) || (VALUES(pattern) == NULL)) {
		return FALSE;
	}

	for (GSList *cur = VALUES(pattern); cur != NULL; cur = g_slist_next(cur)) {
		const noteValue_t *nv = (const noteValue_t *) cur->data;
		const int newMidi = noteValueToMidi(nv) + delta;
		if ((newMidi < 0) || (newMidi > 127)) {
			return FALSE;
		}
	}

	return TRUE;
}

static void cbTransposeNoteValues(void *data)
{
	MARK();

	const int delta = (int) (intptr_t) data;
	gboolean locked = FALSE;
	err_t err;
	err_t *e = &err;

	initErr(e);

	if ((current.pattern == NULL) || (!canTransposeNoteValues(current.pattern, delta))) {
		return;
	}

	lock(TRUE);
	locked = TRUE;

	terror(unsoundPattern(current.pattern, e))

	for (GSList *cur = VALUES(current.pattern); cur != NULL; cur = g_slist_next(cur)) {
		noteValue_t *nv = (noteValue_t *) cur->data;
		char oldAuto[32];
		char newAuto[32];

		snprintf(oldAuto, sizeof(oldAuto), "%c%s %d",
		  NOTE2CHAR(nv->note), nv->sharp ? "#" : "", (int) nv->octave);

		const int newMidi = noteValueToMidi(nv) + delta;
		uint8_t newNote = 0;
		gboolean newSharp = FALSE;
		int8_t newOctave = 0;
		midiToNoteValueFields(newMidi, &newNote, &newSharp, &newOctave);

		const bool wasAutoName = (nv->name != NULL) && (strcmp(nv->name, oldAuto) == 0);
		nv->note = newNote;
		nv->sharp = newSharp;
		nv->octave = newOctave;

		if (wasAutoName) {
			snprintf(newAuto, sizeof(newAuto), "%c%s %d",
			  NOTE2CHAR(newNote), newSharp ? "#" : "", (int) newOctave);
			free(nv->name);
			nv->name = kstrdup(newAuto);
		}
	}

	unlock();
	locked = FALSE;

	render();
	showDialog(getValuesDialog);

finish:
	if (locked) {
		unlock();
	}
}

static CompositeComponent *getValuesVelocitiesDialog(
  DialogComponent *dialogComponent, gboolean velocities)
{
	MARK();

	GSList *cur = NULL;
	const bool isCtrl = (!velocities) && IS_CONTROLLER(current.pattern);
	const bool isNoteValues = (!velocities) && IS_NOTE(current.pattern);
	Colour accent = isCtrl ? KTheme::badgeCtrl
	  : (velocities ? KTheme::playhead : KTheme::badgeNote);
	ScrollableListDialogComponent *result = new ScrollableListDialogComponent(
	  dialogComponent,
	  velocities ? "Velocities" : (isCtrl ? "Controller Values" : "Note Values"),
	  velocities ? "No velocities yet - click 'Add' below"
	             : "No values yet - click 'Add' below");
	FixedRowListComponent *list = result->getListContent();

	for (cur = velocities ? VELOCITIES(current.pattern) :
	  VALUES(current.pattern); cur != NULL; cur = g_slist_next(cur)) {
		void *value = cur->data;
		const char *rowName = velocities
		  ? (const char *) VELOCITY_NAME(value, TYPE(current.pattern))
		  : (const char *) VALUE_NAME(value, TYPE(current.pattern));
		ListRowComponent *row = new ListRowComponent(list, rowName, accent);
		SimpleButton *editBtn = getSimpleButton(row, "Edit", velocities ?
		  cbSetupVelocity : cbSetupValue, value);
		styleButton(editBtn, KTheme::btnNav);
		SimpleButton *delBtn = getSimpleButton(row, "Delete", velocities ?
		  cbDeleteVelocity : cbDeleteValue, cur);
		const gboolean canDelete = velocities ?
		  (!isVelocityInUse(current.pattern, cur)) :
		  (!isValueInUse(current.pattern, cur));
		styleButton(delBtn, canDelete ? KTheme::lockOn.darker(0.25f) : KTheme::btnFile);
		delBtn->setEnabled(canDelete);
		row->setButtons(editBtn, delBtn);
	}

	if (isNoteValues) {
		CompositeComponent *transposeRow = result->addActionRow();
		struct { const char *label; int delta; } btns[4] = {
			{ "-1 Oct",  -12 },
			{ "-1 Semi", -1  },
			{ "+1 Semi",  1  },
			{ "+1 Oct",   12 }
		};
		for (int i = 0; i < 4; i++) {
			SimpleButton *b = getSimpleButton(transposeRow, btns[i].label,
			  cbTransposeNoteValues, (void *) (intptr_t) btns[i].delta);
			styleButton(b, KTheme::btnGroove);
			b->setEnabled(canTransposeNoteValues(current.pattern, btns[i].delta));
		}
	}

	result->addFooterButton("+ Add",
	  velocities ? cbSetupVelocity : cbSetupValue, NULL, KTheme::btnStruct);

	dialogComponent->setDialogSize(420, isNoteValues ? 400 : 360);

	return result;
}

static CompositeComponent *getValuesDialog(DialogComponent *dialogComponent)
{
	MARK();

	return getValuesVelocitiesDialog(dialogComponent, FALSE);
}

static CompositeComponent *getVelocitiesDialog(
  DialogComponent *dialogComponent)
{
	MARK();

	return getValuesVelocitiesDialog(dialogComponent, TRUE);
}

static pattern_t *clonePattern(pattern_t *cloneMe)
{
	MARK();

	MemoryOutputStream *memoryOutputStream = NULL;
	MemoryInputStream *memoryInputStream = NULL;
	pattern_t *result = NULL;
	err_t err;
	err_t *e = &err;

	initErr(e);

	memoryOutputStream = new MemoryOutputStream();
	terror(loadStorePattern(((pattern_t **) &cloneMe),
	  memoryOutputStream, FALSE, ((pattern_t *) PARENT(cloneMe)), e))
	memoryOutputStream->flush();

	memoryInputStream = new MemoryInputStream(memoryOutputStream->getData(),
	  memoryOutputStream->getDataSize(), FALSE);
	terror(loadStorePattern(((pattern_t **) &result),
	  memoryInputStream, TRUE, (pattern_t *) NULL, e))

finish:
	if (memoryOutputStream != NULL) {
		delete memoryOutputStream;
	}
	if (memoryInputStream != NULL) {
		delete memoryInputStream;
	}
	return result;
}

static void cbAssignToBank(void *data)
{
	MARK();

	uint32_t idx = GPOINTER_TO_UINT(data);
	String customName = (bankNameEntry != NULL) ? bankNameEntry->getText().trim() : String();
	bankNameEntry = NULL;

	if (((pattern_t *) banks[idx]) != NULL) {
		freePattern(((pattern_t *) banks[idx]));
	}

	pattern_t *cloned = clonePattern(current.pattern);
	if (cloned != NULL) {
		free(NAME(cloned));
		if (customName.isNotEmpty()) {
			NAME(cloned) = kstrdup(customName.toRawUTF8());
			lock(FALSE);
			if (current.pattern != NULL) {
				free(NAME(current.pattern));
				NAME(current.pattern) = kstrdup(customName.toRawUTF8());
			}
			unlock();
		} else {
			NAME(cloned) = kstrdup("<TOP>");
		}
	}
	banks[idx] = cloned;

	render();

	destroyDialog();
}

static void cbEditFromBank(void *data)
{
	MARK();

	uint32_t idx = GPOINTER_TO_UINT(data);
	pattern_t *pattern = clonePattern(((pattern_t *) banks[idx]));
	err_t err;
	err_t *e = &err;

	initErr(e);

	destroyDialog();

	terror(setLive(pattern, e))

	enterPattern(pattern);

finish:
	return;
}

class PianoRollKeyButton : public SimpleButton
{
public:
	PianoRollKeyButton(Component *parent, uint32_t bankIdx, const char *noteLabel,
	  bool isBlackKey, const char *patternName, bool isLiveMode,
	  fnButtonCallback_t callback, void *data)
	  : SimpleButton(parent, "", callback, data),
	    bankIdx(bankIdx), label(noteLabel), blackKey(isBlackKey),
	    occupied(patternName != NULL), liveMode(isLiveMode),
	    assignedName(patternName != NULL ? String::fromUTF8(patternName) : String())
	{
		setMouseCursor(MouseCursor::PointingHandCursor);
	}

	void paintButton(Graphics& g, bool isHighlighted, bool isDown) override
	{
		auto bounds = getLocalBounds().toFloat().reduced(1.0f, 0.5f);
		const float alpha = isEnabled() ? 1.0f : 0.38f;
		const float keyColW = 108.0f;

		auto keyRect = bounds.withWidth(keyColW);
		auto laneRect = bounds.withLeft(keyRect.getRight() + 2.0f);

		// Right-hand lane background
		Colour laneBg = this->occupied ? Colour(0xff232a36) : Colour(0xff161a22);
		if (isDown && isEnabled()) {
			laneBg = laneBg.darker(0.15f);
		} else if (isHighlighted && isEnabled()) {
			laneBg = this->occupied ? Colour(0xff2c3545) : Colour(0xff1f2632);
		}
		g.setColour(laneBg.withAlpha(alpha));
		g.fillRoundedRectangle(laneRect, 4.0f);

		g.setColour((isHighlighted && isEnabled()
		  ? KTheme::playheadGlow : (this->occupied ? KTheme::playhead.withAlpha(0.7f) : KTheme::borderSubtle)).withAlpha(alpha));
		g.drawRoundedRectangle(laneRect, 4.0f, this->occupied ? 1.2f : 0.8f);

		// Left-hand piano key (white or black key)
		if (this->blackKey) {
			// White-key gutter behind black key
			g.setColour(Colour(0xff282f3c).withAlpha(alpha));
			g.fillRoundedRectangle(keyRect, 3.0f);

			auto blackRect = keyRect.reduced(1.5f, 2.0f).withTrimmedRight(18.0f);
			Colour bkCol = this->occupied ? Colour(0xff382518) : Colour(0xff0d1016);
			if (isDown && isEnabled()) {
				bkCol = KTheme::playhead.darker(0.2f);
			} else if (isHighlighted && isEnabled()) {
				bkCol = Colour(0xff252b36);
			}
			g.setColour(bkCol.withAlpha(alpha));
			g.fillRoundedRectangle(blackRect, 3.0f);
			g.setColour((this->occupied ? KTheme::playhead : KTheme::borderBright).withAlpha(alpha));
			g.drawRoundedRectangle(blackRect, 3.0f, 1.0f);

			g.setColour((this->occupied ? KTheme::playheadGlow : KTheme::textPrimary).withAlpha(alpha));
			g.setFont(Font(FontOptions(11.5f, Font::bold)));
			g.drawFittedText(this->label, blackRect.reduced(6, 0).toNearestInt(),
			  Justification::centredLeft, 1);
		} else {
			Colour wkCol = this->occupied ? Colour(0xffe7d5c0) : Colour(0xffcfd6e2);
			if (isDown && isEnabled()) {
				wkCol = KTheme::playheadGlow;
			} else if (isHighlighted && isEnabled()) {
				wkCol = Colours::white;
			}
			g.setColour(wkCol.withAlpha(alpha));
			g.fillRoundedRectangle(keyRect, 3.0f);
			g.setColour((this->occupied ? KTheme::playhead : Colour(0xff8e99aa)).withAlpha(alpha));
			g.drawRoundedRectangle(keyRect, 3.0f, 1.0f);

			g.setColour(KTheme::textDark.withAlpha(alpha));
			g.setFont(Font(FontOptions(12.0f, Font::bold)));
			g.drawFittedText(this->label, keyRect.reduced(8, 0).toNearestInt(),
			  Justification::centredLeft, 1);
		}

		// Occupied status & pattern name in lane
		auto textArea = laneRect.reduced(10.0f, 2.0f).toNearestInt();
		const char *actionStr = this->liveMode ? "Edit" : (this->occupied ? "Replace" : "Assign");
		if (isHighlighted && isEnabled()) {
			auto badge = textArea.removeFromRight(68).reduced(0, 3);
			g.setColour(this->occupied ? KTheme::playhead : KTheme::btnStruct.brighter(0.25f));
			g.fillRoundedRectangle(badge.toFloat(), 4.0f);
			g.setColour(this->occupied ? KTheme::textDark : KTheme::textPrimary);
			g.setFont(Font(FontOptions(11.0f, Font::bold)));
			g.drawFittedText(actionStr, badge, Justification::centred, 1);
			textArea.removeFromRight(6);
		}

		if (this->occupied) {
			g.setColour(KTheme::playheadGlow.withAlpha(alpha));
			g.fillEllipse((float) textArea.getX(),
			  (float) textArea.getCentreY() - 3.5f, 7.0f, 7.0f);
			textArea.removeFromLeft(13);
			g.setColour(KTheme::textPrimary.withAlpha(alpha));
			g.setFont(Font(FontOptions(12.5f, Font::bold)));
			g.drawFittedText(this->assignedName, textArea,
			  Justification::centredLeft, 1);
		} else {
			g.setColour(KTheme::textMuted.withAlpha(0.55f * alpha));
			g.setFont(Font(FontOptions(11.5f, Font::plain)));
			g.drawFittedText(this->liveMode ? "Empty" : "Click key to assign",
			  textArea, Justification::centredLeft, 1);
		}
	}

private:
	uint32_t bankIdx;
	String label;
	bool blackKey;
	bool occupied;
	bool liveMode;
	String assignedName;
};

static void formatBankKeyLabel(uint32_t bankIdx, char *buf, size_t bufSize,
  bool *outBlackKey)
{
	static const char *names[12] = {
		"C", "C#", "D", "D#", "E", "F",
		"F#", "G", "G#", "A", "A#", "B"
	};
	static const bool isBlack[12] = {
		false, true, false, true, false, false,
		true, false, true, false, true, false
	};

	const int semitone = (int) (bankIdx % 12u);
	const int octave = BANK_OCTAVE_MIN + (int) (bankIdx / 12u);
	if (octave > 0) {
		snprintf(buf, bufSize, "%s+%d", names[semitone], octave);
	} else {
		snprintf(buf, bufSize, "%s%d", names[semitone], octave);
	}
	if (outBlackKey != NULL) {
		*outBlackKey = isBlack[semitone];
	}
}

class BankNameRowComponent : public Component
{
public:
	BankNameRowComponent(const String& initialName)
	  : label(NULL), editor(NULL)
	{
		this->label = new SimpleLabel(this, "Bank name:");
		this->label->setJustificationType(Justification::centredLeft);
		this->editor = new TextEditor();
		this->editor->setFont(Font(FontOptions(13.0f, Font::plain)));
		this->editor->setTextToShowWhenEmpty("Optional name (defaults to child patterns)", KTheme::textMuted);
		this->editor->setText(initialName, false);
		this->addAndMakeVisible(this->editor);
	}

	~BankNameRowComponent() override {
		delete this->editor;
		delete this->label;
	}

	TextEditor *getEditor() {
		return this->editor;
	}

	void resized() override {
		auto area = getLocalBounds();
		this->label->setBounds(area.removeFromLeft(84));
		area.removeFromLeft(6);
		this->editor->setBounds(area);
	}

private:
	SimpleLabel *label;
	TextEditor *editor;
};

static String formatBankDisplayName(pattern_t *bank)
{
	if (bank == NULL) {
		return String();
	}

	const char *rootName = NAME(bank);
	const bool hasCustomName = (rootName != NULL) && (rootName[0] != '\0')
	  && (strcmp(rootName, "<TOP>") != 0);

	String childrenSummary;
	uint32_t childCount = 0;
	for (GSList *cur = (GSList *) CHILDREN(bank); cur != NULL;
	  cur = g_slist_next(cur)) {
		pattern_t *child = (pattern_t *) cur->data;
		if (childCount > 0) {
			childrenSummary += ", ";
		}
		childrenSummary += ((NAME(child) != NULL) && (NAME(child)[0] != '\0'))
		  ? String::fromUTF8(NAME(child)) : String("<unnamed>");
		childCount++;
	}

	if (hasCustomName) {
		String result = String::fromUTF8(rootName);
		if (childCount > 0) {
			result += "  [" + childrenSummary + "]";
		}
		return result;
	}

	if (childCount > 0) {
		return childrenSummary;
	}

	return String("(empty pattern)");
}

static CompositeComponent *getBanksDialog(
  DialogComponent *dialogComponent)
{
	MARK();

	bankNameEntry = NULL;

	ScrollableListDialogComponent *result = new ScrollableListDialogComponent(
	  dialogComponent,
	  live ? "Live Banks (C-2 to B+2) - Select to Edit"
	       : "Assign Pattern to Piano Key (C-2 to B+2)",
	  "No banks");
	FixedRowListComponent *list = result->getListContent();

	if (!live) {
		String initialName;
		if ((current.pattern != NULL) && (NAME(current.pattern) != NULL)
		  && (NAME(current.pattern)[0] != '\0')
		  && (strcmp(NAME(current.pattern), "<TOP>") != 0)) {
			initialName = String::fromUTF8(NAME(current.pattern));
		}
		BankNameRowComponent *nameRow = new BankNameRowComponent(initialName);
		result->setTopRow(nameRow);
		bankNameEntry = nameRow->getEditor();
	}

	// Display highest key (B+2, bank 59) at top down to lowest key (C-2, bank 0) at bottom
	for (int i = NR_BANKS - 1; i >= 0; i--) {
		const uint32_t idx = (uint32_t) i;
		char label[16];
		bool isBlack = false;
		formatBankKeyLabel(idx, label, sizeof(label), &isBlack);

		pattern_t *assigned = (pattern_t *) banks[idx];
		String displayName = formatBankDisplayName(assigned);
		const char *patternName = (assigned != NULL)
		  ? displayName.toRawUTF8()
		  : NULL;

		PianoRollKeyButton *keyBtn = new PianoRollKeyButton(
		  list, idx, label, isBlack, patternName, live != 0,
		  live ? cbEditFromBank : cbAssignToBank, GUINT_TO_POINTER(idx));
		keyBtn->setEnabled(live ? (assigned != NULL) : TRUE);
	}

	dialogComponent->setDialogSize(480, live ? 440 : 480);

	// Center scroll around C0 (bank 24, row index 35 from top)
	if (Viewport *vp = dynamic_cast<Viewport *>(list->getParentComponent())) {
		const int c0Row = (NR_BANKS - 1) - 24;
		const int y = jmax(0, c0Row * (FixedRowListComponent::kRowHeight + FixedRowListComponent::kRowGap) - 140);
		vp->setViewPosition(0, y);
	}

	return result;
}

static CompositeComponent *getPatternListDialog(
  DialogComponent *dialogComponent)
{
	MARK();

	ScrollableListDialogComponent *result = new ScrollableListDialogComponent(
	  dialogComponent,
	  (patternList.hideMe != NULL) ? "Siblings" : "Children",
	  "No patterns yet - click '+ Add' below");
	FixedRowListComponent *list = result->getListContent();

	for (GSList *cur = (GSList *) CHILDREN(patternList.parent); cur != NULL;
	  cur = g_slist_next(cur)) {
		pattern_t *pattern = (pattern_t*) cur->data;

		if (pattern == patternList.hideMe) {
			continue;
		}

		Colour accent = IS_NOTE(pattern) ? KTheme::badgeNote
		  : (IS_CONTROLLER(pattern) ? KTheme::badgeCtrl : KTheme::badgeDummy);
		const char *tag = IS_NOTE(pattern) ? "NOTE"
		  : (IS_CONTROLLER(pattern) ? "CC" : "DUMMY");
		char rowText[160];
		snprintf(rowText, sizeof(rowText), "%s   [%s]",
		  (NAME(pattern) != NULL) ? NAME(pattern) : "?", tag);

		ListRowComponent *row = new ListRowComponent(list, rowText, accent);
		SimpleButton *enterBtn = getSimpleButton(row, "Enter", cbEnterPattern, pattern);
		styleButton(enterBtn, KTheme::btnNav);
		SimpleButton *delBtn = getSimpleButton(row, "Delete", cbDeletePattern, cur);
		const gboolean canDelete = (CHILDREN(pattern) == NULL);
		styleButton(delBtn, canDelete ? KTheme::lockOn.darker(0.25f) : KTheme::btnFile);
		delBtn->setEnabled(canDelete);
		row->setButtons(enterBtn, delBtn);
	}

	result->addFooterButton("+ Add", cbAddPattern, NULL, KTheme::btnStruct);

	dialogComponent->setDialogSize(420, 360);

	return result;
}

static CompositeComponent *getBarsDialog(DialogComponent *dialogComponent)
{
	MARK();

	CompositeComponent *result =
	  getNumberPickerDialog(dialogComponent, cbPickBars,
	  cbSetBars, NR_BARS(current.pattern), current.pattern);

	return result;
}

static CompositeComponent *getStepsPerBarDialog(
  DialogComponent *dialogComponent)
{
	MARK();

	CompositeComponent *result =
	  getNumberPickerDialog(dialogComponent, cbPickStepsPerBar,
	  cbSetStepsPerBar,  NR_STEPS_PER_BAR(current.pattern), current.pattern);

	return result;
}

static void liveMode(void)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);

	setLive(NULL, e);

	render();
}

static void cbParentOrMode(void *data)
{
	MARK();

	if (current.pattern != patterns.root) {
		enterPattern(PARENT(current.pattern));
	} else {
		liveMode();
	}
}

static void cbTopOrAssignOrEdit(void *data)
{
	MARK();

	if (live) {
		showDialog(getBanksDialog);
	} else if (current.pattern != patterns.root) {
		enterPattern(((pattern_t  *) patterns.root));
	} else {
		showDialog(getBanksDialog);
	}
}

static void cbPromote(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(promotePattern(current.pattern, e))

	render();

finish:
	return;
}

static void cbLoad(void *data)
{
	MARK();

	ignoreUnused(data);

	Component::SafePointer<KVstSequencerAudioProcessorEditor> safeEd(
	  application.kVstSequencerAudioProcessorEditor);

	activeFileChooser = std::make_unique<FileChooser>("Select path ...",
	  File::getSpecialLocation(File::userHomeDirectory),
	  FILE_PATTERN);

	activeFileChooser->launchAsync(
	  FileBrowserComponent::openMode | FileBrowserComponent::canSelectFiles,
	  [safeEd](const FileChooser& chooser) {
		if (safeEd == nullptr) {
			return;
		}
		KEditorScope scope(safeEd->getEditorContext());
		err_t error;
		err_t *e = &error;
		gboolean locked = FALSE;
		pattern_t *pattern = NULL;
		std::unique_ptr<FileInputStream> fileInputStream;
		File file = chooser.getResult();

		initErr(e);

		if ((!initialised) || live || (patterns.root == NULL) || (file == File())) {
			return;
		}

		if (!file.hasFileExtension(EXTENSION)) {
			file = File(file.getFullPathName() + EXTENSION);
		}

		fileInputStream = std::make_unique<FileInputStream>(file);
		terror(failIfFalse(fileInputStream->openedOk()))
		terror(loadStorePattern(&pattern, fileInputStream.get(), TRUE,
		  (pattern_t *) patterns.root, e))
		lock(TRUE);
		locked = TRUE;
		if ((IS_DUMMY(pattern))&&(NR_USERSTEPS(pattern) == 1)&&
		  IS_SET(USERSTEP_AT(pattern, 0), TYPE(pattern))) {
			for (GSList *cur = ((GSList *) CHILDREN(pattern)); cur != NULL;
			  cur = g_slist_next(cur)) {
				pattern_t *child = (pattern_t *) cur->data;

				PARENT(child) = (pattern_t *) patterns.root;
				patterns.root->children =
				  g_slist_append((GSList *) patterns.root->children, child);
			}
			g_slist_free((GSList *) CHILDREN(pattern));
			CHILDREN(pattern) = NULL;
			freePattern(pattern);
		} else {
			patterns.root->children =
			  g_slist_append((GSList *) patterns.root->children, pattern);
		}
		pattern = NULL;

		unlock();
		locked = FALSE;

		render();

	finish:
		if (locked) {
			unlock();
		}
		if (pattern != NULL) {
			freePattern(pattern);
		}
		if (hasFailed(e)) {
			AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,
			  "Error", err2string(e));
		}
	});
}

static void cbStore(void *data)
{
	MARK();

	ignoreUnused(data);

	Component::SafePointer<KVstSequencerAudioProcessorEditor> safeEd(
	  application.kVstSequencerAudioProcessorEditor);

	activeFileChooser = std::make_unique<FileChooser>("Select path ...",
	  File::getSpecialLocation(File::userHomeDirectory),
	  FILE_PATTERN);

	activeFileChooser->launchAsync(
	  FileBrowserComponent::saveMode | FileBrowserComponent::canSelectFiles
	    | FileBrowserComponent::warnAboutOverwriting,
	  [safeEd](const FileChooser& chooser) {
		if (safeEd == nullptr) {
			return;
		}
		KEditorScope scope(safeEd->getEditorContext());
		std::unique_ptr<FileOutputStream> fileOutputStream;
		err_t error;
		err_t *e = &error;
		File file = chooser.getResult();

		initErr(e);

		if ((!initialised) || (current.pattern == NULL) || (file == File())) {
			return;
		}

		if (!file.hasFileExtension(EXTENSION)) {
			file = File(file.getFullPathName() + EXTENSION);
		}

		fileOutputStream = std::make_unique<FileOutputStream>(file);
		terror(failIfFalse(fileOutputStream->openedOk()))
		terror(failIfFalse(fileOutputStream->setPosition(0)))
		terror(failIfFalse(fileOutputStream->truncate().wasOk()))

		terror(loadStorePattern(&current.pattern, fileOutputStream.get(),
		  FALSE, (pattern_t *) patterns.root, e))
		fileOutputStream->flush();

	finish:
		if (hasFailed(e)) {
			AlertWindow::showMessageBoxAsync(MessageBoxIconType::WarningIcon,
			  "Error", err2string(e));
		}
	});
}

static void cbBars(void *data)
{
	MARK();

	showDialog(getBarsDialog);
}

static void cbShuffleWithParent(void *data)
{
	MARK();

	if (live || (current.pattern == NULL)) {
		return;
	}

	gboolean locked = FALSE;

	lock(TRUE);
	locked = TRUE;

	if (current.pattern->shufflingWithParent) {
		SHUFFLE(current.pattern) = ACTUAL_SHUFFLE(current.pattern);
		SHUFFLE_RATE(current.pattern) = ACTUAL_SHUFFLE_RATE(current.pattern);
	}
	current.pattern->shufflingWithParent = !current.pattern->shufflingWithParent;
	render();

finish:
	if (locked) {
		unlock();
	}
}

static void cbShuffleRate(void *data)
{
	MARK();

	ignoreUnused(data);

	if (live || (current.pattern == NULL)) {
		return;
	}

	lock(TRUE);
	SHUFFLE_RATE(current.pattern) =
	  (SHUFFLE_RATE(current.pattern) == SHUFFLE_RATE_8TH)
	    ? SHUFFLE_RATE_16TH : SHUFFLE_RATE_8TH;
	unlock();

	render();
}

static void cbShuffleChanged(void)
{
	MARK();

	if (live || (current.pattern == NULL) || (shuffleSlider == NULL)) {
		return;
	}

	gboolean locked = FALSE;

	lock(TRUE);
	locked = TRUE;

	SHUFFLE(current.pattern) =
	  (int8_t) jlimit(-100, 100, (int) std::lround(shuffleSlider->getValue()));

	if (locked) {
		unlock();
	}

	if (headerBar != NULL) {
		headerBar->repaint();
	}
}

static void cbStepsPerBar(void *data)
{
	MARK();

	showDialog(getStepsPerBarDialog);
}

static void doChildren(pattern_t *parent, pattern_t *hideMe)
{
	MARK();

	patternList.parent = parent;
	patternList.hideMe = hideMe;

	showDialog(getPatternListDialog);
}

static void cbChildren(void *data)
{
	MARK();

	doChildren(current.pattern, NULL);
}

static void shiftPattern2(pattern_t *pattern, int32_t shiftBy, err_t *e)
{
	terror(adjustSteps(pattern, NR_BARS(pattern),
	  NR_USERSTEPS_PER_BAR(pattern), shiftBy, e))

	for (GSList *cur = (GSList *) CHILDREN(pattern); cur != NULL;
	  cur = g_slist_next(cur)) {
		pattern_t *child = (pattern_t *) cur->data;
		terror(shiftPattern2(child, (shiftBy * (NR_USERSTEPS_PER_BAR(child)
		  / NR_USERSTEPS_PER_BAR(pattern))), e))
	}

finish:
	return;
}

static void shiftPattern(pattern_t *pattern, gboolean right, err_t *e)
{
	terror(shiftPattern2(pattern, right ? 1 : -1, e))

	render();

finish:
	return;
}

static void cbShiftRight(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(shiftPattern(current.pattern, TRUE, e))

finish:
	return;
}

static void cbShiftLeft(void *data)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);

	terror(shiftPattern(current.pattern, FALSE, e))

finish:
	return;
}

static void cbSiblings(void *data)
{
	MARK();

	doChildren(PARENT(current.pattern), current.pattern);
}

static void cbPrevious(void *data)
{
	MARK();

	current.bar--;

	render();
}

static void cbNext(void *data)
{
	MARK();

	current.bar++;

	render();
}

static void cbValues(void *data)
{
	MARK();

	showDialog(getValuesDialog);
}

static void cbVelocities(void *data)
{
	MARK();

	showDialog(getVelocitiesDialog);
}

static void cbRandomise(void *data)
{
	MARK();

	if (randomising || (current.pattern == NULL) || (randomiseSlider == NULL)) {
		goto finish;
	}
	randomising = TRUE;
	randomise(current.pattern, current.bar,
	  (uint8_t) jlimit(0, 100, (int) std::lround(randomiseSlider->getValue())));

	render();

	randomising = FALSE;

finish:
	return;
}

static CompositeComponent *getCentreBox(CompositeComponent *compositeComponent)
{
	MARK();

	CompositeComponent *valuesBox = NULL;
	CompositeComponent *randomisationBox = NULL;
	CompositeComponent *loadStoreBox = NULL;
	CompositeComponent *barsAndStepsPerBarBox = NULL;
	CompositeComponent *shuffleBox = NULL;
	CompositeComponent *result = getBox(compositeComponent, TRUE);
	CompositeComponent *box = getBox(result, FALSE);

	parentOrModeButton = getSimpleButton(box, "Parent!", cbParentOrMode, NULL);
	styleButton(parentOrModeButton, KTheme::btnNav);
	topOrAssignOrEditButton =
	  getSimpleButton(box, "Top!", cbTopOrAssignOrEdit, NULL);
	styleButton(topOrAssignOrEditButton, KTheme::btnNav);

	promoteButton = getSimpleButton(box, "Promote", cbPromote, NULL);
	styleButton(promoteButton, KTheme::btnNav);

	loadStoreBox = getBox(box, TRUE);

	loadButton = getSimpleButton(loadStoreBox, "Load ...", cbLoad, NULL);
	styleButton(loadButton, KTheme::btnFile);
	storeButton = getSimpleButton(loadStoreBox, "Store ...", cbStore, NULL);
	styleButton(storeButton, KTheme::btnFile);

	barsAndStepsPerBarBox = getBox(box, TRUE);

	barsButton = getSimpleButton(barsAndStepsPerBarBox, "Bars ...", cbBars, NULL);
	styleButton(barsButton, KTheme::btnStruct);
	stepsPerBarButton =
	  getSimpleButton(barsAndStepsPerBarBox, "Steps per Bar ...", cbStepsPerBar, NULL);
	styleButton(stepsPerBarButton, KTheme::btnStruct);

	shuffleBox = getBox(box, TRUE);

	{
		CompositeComponent *shuffleTopRow = getBox(shuffleBox, FALSE);
		shuffleWithParentButton = getSimpleButton(shuffleTopRow, "Parent: OFF", cbShuffleWithParent, NULL);
		styleButton(shuffleWithParentButton, KTheme::btnGroove);
		shuffleRateButton = getSimpleButton(shuffleTopRow, "1/16", cbShuffleRate, NULL);
		styleButton(shuffleRateButton, KTheme::btnGroove);
	}

	shuffleSlider = new Slider(Slider::LinearBar, Slider::TextBoxBelow);
	shuffleSlider->setRange(-100.0, 100.0, 1.0);
	shuffleSlider->setValue(0.0, dontSendNotification);
	shuffleSlider->textFromValueFunction = [](double v) {
		const int iv = (int) std::lround(v);
		if (iv > 0) {
			return "+" + String(iv) + "%";
		}
		return String(iv) + "%";
	};
	shuffleSlider->setTextBoxIsEditable(true);
	{
		KEditorContext *ctx = kVstActiveEditor;
		shuffleSlider->onValueChange = [ctx]() {
			KEditorScope scope(ctx);
			cbShuffleChanged();
		};
	}
	shuffleBox->addAndMakeVisible(shuffleSlider);

	box = getBox(result, FALSE);
	childrenButton = getSimpleButton(box, "Children ...", cbChildren, NULL);
	styleButton(childrenButton, KTheme::btnNav);
	siblingsButton = getSimpleButton(box, "Siblings ...", cbSiblings, NULL);
	styleButton(siblingsButton, KTheme::btnNav);
	previousButton = getSimpleButton(box, "Previous", cbPrevious, NULL);
	styleButton(previousButton, KTheme::btnStruct);
	nextButton = getSimpleButton(box, "Next", cbNext, NULL);
	styleButton(nextButton, KTheme::btnStruct);
	valuesBox = getBox(box, TRUE);
	valuesButton = getSimpleButton(valuesBox, "Values ...", cbValues, NULL);
	styleButton(valuesButton, KTheme::btnValues);
	velocitiesButton =
	  getSimpleButton(valuesBox, "Velocities ...", cbVelocities, NULL);
	styleButton(velocitiesButton, KTheme::btnValues);
	randomisationBox = getBox(box, TRUE);

	randomiseButton =
	  getSimpleButton(randomisationBox, "Randomise!", cbRandomise, NULL);
	styleButton(randomiseButton, KTheme::btnGroove);
	randomiseSlider = new Slider(Slider::LinearBar, Slider::TextBoxBelow);
	randomiseSlider->setRange(0.0, 100.0, 1.0);
	randomiseSlider->setValue(50.0, dontSendNotification);
	randomiseSlider->setTextValueSuffix("%");
	randomiseSlider->setTextBoxIsEditable(true);
	randomisationBox->addAndMakeVisible(randomiseSlider);

	return result;
}

static CompositeComponent *getLowestBox(
  CompositeComponent *compositeComponent)
{
	MARK();

	CompositeComponent *result = getBox(compositeComponent, FALSE);

	shiftLeftButton = getSimpleButton(result, "<< SHIFT", cbShiftLeft, NULL);
	styleButton(shiftLeftButton, KTheme::btnShift);
	shiftRightButton = getSimpleButton(result, "SHIFT >>", cbShiftRight, NULL);
	styleButton(shiftRightButton, KTheme::btnShift);

	return result;
}

static CompositeComponent *getLowerBox(CompositeComponent *compositeComponent)
{
	MARK();

	CompositeComponent *result = getBox(compositeComponent, TRUE);
	stepsViewport = new StepsViewport(result);

	return result;
}

class MainLayoutComponent : public CompositeComponent
{
public:
	MainLayoutComponent(Component *parent)
	  : CompositeComponent(parent, TRUE),
	    header(NULL), toolbar(NULL), gridArea(NULL), footer(NULL)
	{
	}

	void setSections(HeaderBarComponent *h, CompositeComponent *tb,
	  CompositeComponent *grid, CompositeComponent *ft)
	{
		this->header = h;
		this->toolbar = tb;
		this->gridArea = grid;
		this->footer = ft;
	}

	void paint(Graphics& g) override {
		g.fillAll(KTheme::bgCanvas);
		if (this->toolbar != NULL) {
			auto tbBounds = this->toolbar->getBounds().toFloat().expanded(2.0f);
			g.setColour(KTheme::bgPanel);
			g.fillRoundedRectangle(tbBounds, 6.0f);
			g.setColour(KTheme::borderSubtle);
			g.drawRoundedRectangle(tbBounds.reduced(0.5f), 6.0f, 1.0f);
		}
	}

	void resized() override {
		auto area = getLocalBounds();
		const int headerH = 36;
		const int footerH = 36;
		const int toolbarH = jlimit(110, 152, (area.getHeight() * 24) / 100);

		if (this->header != NULL) {
			this->header->setBounds(area.removeFromTop(headerH));
		}

		auto content = area.reduced(8, 6);
		if (this->toolbar != NULL) {
			this->toolbar->setBounds(content.removeFromTop(toolbarH).reduced(2, 2));
		}
		content.removeFromTop(6);
		if (this->footer != NULL) {
			this->footer->setBounds(content.removeFromBottom(footerH));
		}
		content.removeFromBottom(6);
		if (this->gridArea != NULL) {
			this->gridArea->setBounds(content);
		}
	}

private:
	HeaderBarComponent *header;
	CompositeComponent *toolbar;
	CompositeComponent *gridArea;
	CompositeComponent *footer;
};

static CompositeComponent *getApplicationContainer(
  KVstSequencerAudioProcessorEditor *kVstSequencerAudioProcessorEditor)
{
	MARK();

	MainLayoutComponent *result =
	  new MainLayoutComponent(kVstSequencerAudioProcessorEditor);

	headerBar = new HeaderBarComponent(result);
	CompositeComponent *toolbar = getCentreBox(result);
	CompositeComponent *grid = getLowerBox(result);
	CompositeComponent *footer = getLowestBox(result);
	result->setSections(headerBar, toolbar, grid, footer);

	return result;
}

static void setup(KVstSequencerAudioProcessorEditor 
  *kVstSequencerAudioProcessorEditor)
{
	MARK();

	err_t err;
	err_t *e = &err;

	initErr(e);
#ifdef SIGNALLING
#ifdef SIGNALLING_MUX
	signalling.rebuild.criticalSection = new CriticalSection();
#endif
#endif
	kLookAndFeel = std::make_unique<KSequencerLookAndFeel>();
	kVstSequencerAudioProcessorEditor->setLookAndFeel(kLookAndFeel.get());

	application.kVstSequencerAudioProcessorEditor =
	  kVstSequencerAudioProcessorEditor;
	application.compositeComponent =
	  getApplicationContainer(kVstSequencerAudioProcessorEditor);

	kVstSequencerAudioProcessorEditor->setResizable(true, true);
	kVstSequencerAudioProcessorEditor->setResizeLimits(760, 500, 1920, 1200);
	kVstSequencerAudioProcessorEditor->setSize(WINDOW_WIDTH, WINDOW_HEIGHT);

finish:
	return;
}

static void teardown(KVstSequencerAudioProcessorEditor *editor)
{
	MARK();

	activeFileChooser.reset();
	destroyDialog();

	if (application.compositeComponent != NULL) {
		delete application.compositeComponent;
		application.compositeComponent = NULL;
	}
	editor->setLookAndFeel(NULL);
	kLookAndFeel.reset();
	headerBar = NULL;
	stepsViewport = NULL;
	shuffleRateButton = NULL;
	shuffleSlider = NULL;
	randomiseSlider = NULL;
#ifdef SIGNALLING
	if (signalling.stepColumns != NULL) {
		g_slist_free(signalling.stepColumns); signalling.stepColumns = NULL;
	}
	signalling.lastColumn = NULL;
#ifdef SIGNALLING_MUX
	delete signalling.rebuild.criticalSection;
	signalling.rebuild.criticalSection = NULL;
#endif
#endif
}

//==============================================================================
KVstSequencerAudioProcessorEditor::KVstSequencerAudioProcessorEditor(
  KVstSequencerAudioProcessor& p) : AudioProcessorEditor (&p), processor (p)
{
	MARK();

	ctx = std::make_unique<KEditorContext>(p, this);
	KEditorScope scope(ctx.get());

	setup(this);
	enterPattern(((pattern_t *) patterns.root));

	lock(FALSE);
	kVstActiveState->editor = this;
	initialised = TRUE;
	unlock();
}

KVstSequencerAudioProcessorEditor::~KVstSequencerAudioProcessorEditor()
{
	MARK();

	KEditorScope scope(ctx.get());

	lock(FALSE);
	initialised = FALSE;
	kVstActiveState->editor = NULL;
	application.kVstSequencerAudioProcessorEditor = NULL;
	unlock();

	teardown(this);

finish:
	return;
}

//==============================================================================
void KVstSequencerAudioProcessorEditor::paint (Graphics& g)
{
	MARK();

	KEditorScope scope(ctx.get());
	g.fillAll(KTheme::bgCanvas);
}

void KVstSequencerAudioProcessorEditor::resized()
{
	MARK();

	KEditorScope scope(ctx.get());
	if ((application.kVstSequencerAudioProcessorEditor != NULL) &&
	  (application.compositeComponent != NULL)) {
		layout(application.kVstSequencerAudioProcessorEditor,
		  application.compositeComponent);
	}
}

static SimpleLabel *getLabel(Component *parent, const char *text)
{
	//TODO: remove this delegate function
	MARK();

	SimpleLabel *result = new SimpleLabel(parent, text);

	return result;
}

static void runDialog(DialogComponent *dialogComponent)
{
	MARK();

	DialogWindow::LaunchOptions launchOptions;

	destroyDialog();

	launchOptions.dialogTitle = "kVstSequencer";
	launchOptions.dialogBackgroundColour = KTheme::bgPanel;
	launchOptions.content.setOwned(dialogComponent);
	layout(dialogComponent, dialogComponent->getCompositeComponent());
	activeDialogComponent = dialogComponent;
	if (application.compositeComponent != NULL) {
		application.compositeComponent->setEnabled(FALSE);
	}
	dialogWindow = launchOptions.launchAsync();
	if (dialogWindow.getComponent() == NULL) {
		activeDialogComponent = NULL;
		if (application.compositeComponent != NULL) {
			application.compositeComponent->setEnabled(TRUE);
		}
	} else if (kLookAndFeel != NULL) {
		dialogWindow->setLookAndFeel(kLookAndFeel.get());
	}
}

static void showDialog(CompositeComponent * (*fnGetDialog)
  (DialogComponent *))
{
	MARK();

	DialogComponent *dialogComponent =
	  new DialogComponent(fnGetDialog);

	runDialog(dialogComponent);
}
