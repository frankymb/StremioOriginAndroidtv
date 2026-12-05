/* See numwords.h. */
#include <stdio.h>
#include <string.h>
#include "numwords.h"
#ifdef SB_ANDROIDTV
#include "platform/androidtv/atv.h"

/* NewStringUTF takes no 4-byte sequences (emoji): such text stays as it is */
static int plain(const char *s) { for (; *s; s++) if ((unsigned char)*s >= 0xf0) return 0; return 1; }

void numwords_digits(const char *in, const char *lang, char *out, size_t cap) {
  snprintf(out, cap, "%s", in);
  if ((!strchr(in, ' ') && strlen(in) < 8) || !plain(in)) return; /* too short to hold a number worth rewriting */
  JNIEnv *e = atv_env(); jmethodID m = atv_method(e, 0, "numberWords", "(Ljava/lang/String;Ljava/lang/String;)Ljava/lang/String;"); if (!m) return;
  jstring t = (*e)->NewStringUTF(e, in), l = (*e)->NewStringUTF(e, lang);
  jstring r = (jstring)(*e)->CallStaticObjectMethod(e, atv_class(e, 0), m, t, l);
  if (atv_check(e) && r) atv_jstr(e, r, out, cap); /* (atv_jstr frees r) */
  (*e)->DeleteLocalRef(e, t); (*e)->DeleteLocalRef(e, l);
}

void numwords_warm(const char *lang) {
  JNIEnv *e = atv_env(); jmethodID m = atv_method(e, 0, "numberWordsWarm", "(Ljava/lang/String;)V"); if (!m) return;
  jstring l = (*e)->NewStringUTF(e, lang); (*e)->CallStaticVoidMethod(e, atv_class(e, 0), m, l); atv_check(e); (*e)->DeleteLocalRef(e, l);
}
#else
void numwords_digits(const char *in, const char *lang, char *out, size_t cap) { (void)lang; snprintf(out, cap, "%s", in); }
void numwords_warm(const char *lang) { (void)lang; }
#endif
