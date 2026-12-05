/* See numwords.h. Only a number of two words or more worth 100 or more is rewritten: short ones are often part of a
   title as written ("ocho apellidos vascos", "cien años de soledad", "dos hombres y medio") */
#include <stdio.h>
#include <string.h>
#include "numwords.h"
typedef struct { const char *w; int v; } Num;
static const Num UNITS[] = { {"uno",1},{"un",1},{"una",1},{"dos",2},{"tres",3},{"cuatro",4},{"cinco",5},{"seis",6},{"siete",7},{"ocho",8},{"nueve",9},{NULL,0} };
static const Num TEENS[] = { {"diez",10},{"once",11},{"doce",12},{"trece",13},{"catorce",14},{"quince",15},{"dieciséis",16},{"dieciseis",16},{"diecisiete",17},{"dieciocho",18},{"diecinueve",19},
  {"veinte",20},{"veintiuno",21},{"veintiún",21},{"veintiun",21},{"veintidós",22},{"veintidos",22},{"veintitrés",23},{"veintitres",23},{"veinticuatro",24},{"veinticinco",25},{"veintiséis",26},{"veintiseis",26},{"veintisiete",27},{"veintiocho",28},{"veintinueve",29},{NULL,0} };
static const Num TENS[] = { {"treinta",30},{"cuarenta",40},{"cincuenta",50},{"sesenta",60},{"setenta",70},{"ochenta",80},{"noventa",90},{NULL,0} };
static const Num HUNDREDS[] = { {"cien",100},{"ciento",100},{"doscientos",200},{"trescientos",300},{"cuatrocientos",400},{"quinientos",500},{"seiscientos",600},{"setecientos",700},{"ochocientos",800},{"novecientos",900},{NULL,0} };
#define MAXW 64
static int look(const Num *t, const char *w) { for (; t->w; t++) if (!strcmp(t->w, w)) return t->v; return 0; }
/* a number under 1000 starting at word i: the words it takes (0: none) */
static int under1000(char **w, int n, int i, int *val) {
  int j = i, v = 0, x;
  if (j < n && (x = look(HUNDREDS, w[j]))) { v = x; int bare = !strcmp(w[j], "cien"); j++; if (bare) { *val = v; return j - i; } }
  if (j < n && (x = look(TEENS, w[j]))) { v += x; j++; }
  else if (j < n && (x = look(TENS, w[j]))) { v += x; j++; int u; if (j + 1 < n && !strcmp(w[j], "y") && (u = look(UNITS, w[j + 1]))) { v += u; j += 2; } }
  else if (j < n && (x = look(UNITS, w[j]))) { v += x; j++; }
  *val = v; return j - i;
}
static int number(char **w, int n, int i, int *val) {
  int a = 0, used = under1000(w, n, i, &a), j = i + used;
  if (j < n && !strcmp(w[j], "mil") && (!used || (a > 1 && strcmp(w[j - 1], "un") && strcmp(w[j - 1], "una")))) {
    int b = 0; j++; j += under1000(w, n, j, &b); *val = (used ? a : 1) * 1000 + b; return j - i; }
  *val = a; return used;
}
void numwords_es(const char *in, char *out, size_t cap) {
  if (!cap) return;
  char buf[256]; snprintf(buf, sizeof buf, "%s", in ? in : "");
  char *w[MAXW]; int n = 0;
  for (char *p = buf; *p && n < MAXW;) { while (*p == ' ') *p++ = 0; if (!*p) break; w[n++] = p; while (*p && *p != ' ') p++; }
  size_t o = 0; out[0] = 0; int changed = 0;
  for (int i = 0; i < n;) {
    int v = 0, k = number(w, n, i, &v); char num[16]; const char *s = w[i];
    if (k >= 2 && v >= 100) { snprintf(num, sizeof num, "%d", v); s = num; changed = 1; i += k; }
    else i++;
    if (o < cap) { int r = snprintf(out + o, cap - o, "%s%s", o ? " " : "", s); if (r > 0) o += (size_t)r; }
  }
  if (!changed) snprintf(out, cap, "%s", in ? in : ""); /* (nothing to rewrite: the words as typed, their spaces too) */
  else if (in && *in && in[strlen(in) - 1] == ' ') { size_t l = strlen(out); if (l + 1 < cap) { out[l] = ' '; out[l + 1] = 0; } }
}
