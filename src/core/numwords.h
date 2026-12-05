/* Numbers a voice keyboard spelled out, written as digits again, in the app's language (Android TV: ICU, through
   NumberWords.java). Elsewhere the text is copied as it is. */
#include <stddef.h>
void numwords_digits(const char *in, const char *lang, char *out, size_t cap);
void numwords_warm(const char *lang); /* the language's table made ahead, off the main thread */
