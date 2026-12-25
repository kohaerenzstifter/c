/* Copyright 2017 Martin Knappe (martin.knappe at gmail dot com) */

#ifndef _KVSTCOMPAT_H
#define _KVSTCOMPAT_H

#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_MSC_VER) && !defined(__cplusplus)
#define KVST_THREAD_LOCAL __declspec(thread)
#elif defined(__cplusplus)
#define KVST_THREAD_LOCAL thread_local
#else
#define KVST_THREAD_LOCAL _Thread_local
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* Fixed-width types matching GLib ABI for binary .ksq / DAW state compatibility */
typedef int32_t gboolean;
typedef int32_t gint;
typedef uint32_t guint;
typedef uint16_t guint16;
typedef char gchar;
typedef void *gpointer;
typedef const void *gconstpointer;

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#define GPOINTER_TO_UINT(p) ((guint) (uintptr_t) (p))
#define GUINT_TO_POINTER(u) ((gpointer) (uintptr_t) (u))
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

typedef struct _GSList GSList;
struct _GSList {
	gpointer data;
	GSList *next;
};

typedef void (*GFunc)(gpointer data, gpointer user_data);
typedef void (*GDestroyNotify)(gpointer data);
typedef gint (*GCompareFunc)(gconstpointer a, gconstpointer b);

#define g_slist_next(slist) ((slist) ? (((GSList *) (slist))->next) : NULL)

GSList *g_slist_prepend(GSList *list, gpointer data);
GSList *g_slist_append(GSList *list, gpointer data);
GSList *g_slist_delete_link(GSList *list, GSList *link_);
void g_slist_free(GSList *list);
void g_slist_free_full(GSList *list, GDestroyNotify free_func);
void g_slist_foreach(GSList *list, GFunc func, gpointer user_data);
guint g_slist_length(GSList *list);
GSList *g_slist_find(GSList *list, gconstpointer data);
GSList *g_slist_nth(GSList *list, guint n);
gpointer g_slist_nth_data(GSList *list, guint n);
gint g_slist_position(GSList *list, GSList *llink);
GSList *g_slist_insert_sorted(GSList *list, gpointer data, GCompareFunc func);

char *kstrdup(const char *s);
gchar *g_strstrip(gchar *string);

typedef struct _err {
	gboolean failed;
	const char *file;
	int line;
} err_t;

#define failIfFalse(c) do { \
	if (!(c)) { \
		e->failed = TRUE; \
		e->file = __FILE__; \
		e->line = __LINE__; \
	} \
} while (0);

#define defineError() \
	err_t error; \
	if (e == NULL) { \
		e = &error; \
		initErr(e); \
	}

#define initErr(e) do { \
	(e)->failed = FALSE; \
	(e)->file = NULL; \
	(e)->line = 0; \
} while (0);

#define hasFailed(e) ((e)->failed)

#define terror(c) do { \
	c; \
	if (hasFailed(e)) { \
		FILE *file = getErrFile(); \
		fprintf(file, "code %s in %s:%d failed: %s\n", #c, \
		  __FILE__, __LINE__, err2string(e)); \
		goto finish; \
	} \
} while (0);

char *err2string(err_t *e);
FILE *getErrFile(void);
FILE *getOutFile(void);

void *kVstAbortPointer(void);
int8_t kVstAbortNumber(void);
gboolean kVstAbortBoolean(void);

#ifdef __cplusplus
}
#endif

#endif /* _KVSTCOMPAT_H */
