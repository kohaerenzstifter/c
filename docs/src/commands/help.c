#include <glib.h>
#include <stdio.h>

#include "../docs.h"





char *helpAliases[] = { "help", NULL };



gboolean validateArgsHelp(GList *args, context_t *context)
{
	return args == NULL;
}

GList *getCompletionsHelp(context_t *context, const char *line)
{

	GList *result = NULL;

	result = getCompletionsGeneric(context, line, &getNextTokenNoTokens);

	return result;
}

gboolean cmdHelp(context_t *context, GList *args)
{
	printf("Available commands:\n"
			"  help                               Show this help\n"
			"  find                               Search documents by date and/or tags\n"
			"  view|open <doc>                    Open document with viewCommand\n"
			"  edit <doc>                         Edit tags and dates of a document\n"
			"  submit all encrypted|unencrypted   Submit all files from submit/\n"
			"  submit one by one                  Submit files from submit/ interactively\n"
			"  process [N]                        Process up to N (or all) unprocessed documents\n"
			"  quit|exit                          Exit docs\n");
	return FALSE;
}
