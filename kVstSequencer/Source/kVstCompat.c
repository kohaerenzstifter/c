/* Copyright 2017 Martin Knappe (martin.knappe at gmail dot com) */

#include "kVstCompat.h"

#include <ctype.h>

GSList *g_slist_prepend(GSList *list, gpointer data)
{
	GSList *node = (GSList *) malloc(sizeof(GSList));
	if (node == NULL) {
		abort();
	}
	node->data = data;
	node->next = list;
	return node;
}

GSList *g_slist_append(GSList *list, gpointer data)
{
	GSList *node = (GSList *) malloc(sizeof(GSList));
	if (node == NULL) {
		abort();
	}
	node->data = data;
	node->next = NULL;

	if (list == NULL) {
		return node;
	}

	GSList *tail = list;
	while (tail->next != NULL) {
		tail = tail->next;
	}
	tail->next = node;
	return list;
}

GSList *g_slist_delete_link(GSList *list, GSList *link_)
{
	if ((list == NULL) || (link_ == NULL)) {
		return list;
	}

	if (list == link_) {
		GSList *next = list->next;
		free(list);
		return next;
	}

	GSList *prev = list;
	while ((prev->next != NULL) && (prev->next != link_)) {
		prev = prev->next;
	}

	if (prev->next == link_) {
		prev->next = link_->next;
		free(link_);
	}

	return list;
}

void g_slist_free(GSList *list)
{
	while (list != NULL) {
		GSList *next = list->next;
		free(list);
		list = next;
	}
}

void g_slist_free_full(GSList *list, GDestroyNotify free_func)
{
	while (list != NULL) {
		GSList *next = list->next;
		if (free_func != NULL) {
			free_func(list->data);
		}
		free(list);
		list = next;
	}
}

void g_slist_foreach(GSList *list, GFunc func, gpointer user_data)
{
	while (list != NULL) {
		GSList *next = list->next;
		func(list->data, user_data);
		list = next;
	}
}

guint g_slist_length(GSList *list)
{
	guint length = 0;
	while (list != NULL) {
		length++;
		list = list->next;
	}
	return length;
}

GSList *g_slist_find(GSList *list, gconstpointer data)
{
	while (list != NULL) {
		if (list->data == data) {
			return list;
		}
		list = list->next;
	}
	return NULL;
}

GSList *g_slist_nth(GSList *list, guint n)
{
	while ((n-- > 0) && (list != NULL)) {
		list = list->next;
	}
	return list;
}

gpointer g_slist_nth_data(GSList *list, guint n)
{
	GSList *node = g_slist_nth(list, n);
	return (node != NULL) ? node->data : NULL;
}

gint g_slist_position(GSList *list, GSList *llink)
{
	gint i = 0;
	while (list != NULL) {
		if (list == llink) {
			return i;
		}
		i++;
		list = list->next;
	}
	return -1;
}

GSList *g_slist_insert_sorted(GSList *list, gpointer data, GCompareFunc func)
{
	GSList *node = (GSList *) malloc(sizeof(GSList));
	if (node == NULL) {
		abort();
	}
	node->data = data;

	if ((list == NULL) || (func(data, list->data) < 0)) {
		node->next = list;
		return node;
	}

	GSList *cur = list;
	while ((cur->next != NULL) && (func(data, cur->next->data) >= 0)) {
		cur = cur->next;
	}
	node->next = cur->next;
	cur->next = node;
	return list;
}

char *kstrdup(const char *s)
{
	if (s == NULL) {
		return NULL;
	}
	size_t len = strlen(s) + 1;
	char *copy = (char *) malloc(len);
	if (copy != NULL) {
		memcpy(copy, s, len);
	}
	return copy;
}

gchar *g_strstrip(gchar *string)
{
	if (string == NULL) {
		return NULL;
	}

	gchar *start = string;
	while ((*start != '\0') && isspace((unsigned char) *start)) {
		start++;
	}

	size_t len = strlen(start);
	while ((len > 0) && isspace((unsigned char) start[len - 1])) {
		len--;
	}

	if (start != string) {
		memmove(string, start, len);
	}
	string[len] = '\0';
	return string;
}

char *err2string(err_t *e)
{
	static KVST_THREAD_LOCAL char result[256];
	if ((e != NULL) && e->failed) {
		snprintf(result, sizeof(result), "Error in %s:%d (strerror: %s)",
		  (e->file != NULL) ? e->file : "<unknown>", e->line, strerror(errno));
	} else {
		snprintf(result, sizeof(result), "No error");
	}
	return result;
}

FILE *getErrFile(void)
{
	return stderr;
}

FILE *getOutFile(void)
{
	return stdout;
}

void *kVstAbortPointer(void)
{
	abort();
	return NULL;
}

int8_t kVstAbortNumber(void)
{
	abort();
	return 0;
}

gboolean kVstAbortBoolean(void)
{
	abort();
	return FALSE;
}
