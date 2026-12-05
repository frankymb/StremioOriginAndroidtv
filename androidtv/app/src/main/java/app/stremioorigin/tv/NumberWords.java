package app.stremioorigin.tv;

import android.annotation.TargetApi;
import android.icu.text.RuleBasedNumberFormat;
import android.os.Build;

import java.util.HashMap;
import java.util.Locale;
import java.util.Map;

/* Numbers a voice keyboard spelled out, as digits again ("two thousand ninety-nine" -> "2099"), in the app's language.
   ICU writes each number in words and the typed words are matched against those. Android 7 (API 24) and later;
   before that the text stays as it is. */
final class NumberWords {
    static String digits(String text, String lang) {
        if (Build.VERSION.SDK_INT < 24) return text;
        return Icu.digits(text, lang);
    }

    static void warm(final String lang) {
        if (Build.VERSION.SDK_INT < 24) return;
        new Thread(new Runnable() { @Override public void run() { try { Icu.table(lang); } catch (Throwable t) { /* made on demand instead */ } } }, "numwords").start();
    }

    @TargetApi(24)
    private static final class Icu {
        private static String tableLang;
        private static Map<String, Integer> table;
        private static int longest;

        static synchronized Map<String, Integer> table(String lang) {
            if (lang.equals(tableLang)) return table;
            Locale loc = Locale.forLanguageTag(lang);
            RuleBasedNumberFormat f = new RuleBasedNumberFormat(loc, RuleBasedNumberFormat.SPELLOUT);
            Map<String, Integer> m = new HashMap<>();
            longest = 1;
            for (String rules : f.getRuleSetNames()) {
                if (!rules.startsWith("%spellout-numbering") && !rules.startsWith("%spellout-cardinal")) continue;
                boolean year = rules.endsWith("-year");
                /* every number up to 2999 (years), then the round ones */
                for (int n = year ? 1100 : 100; n <= 100000; n += n < 3000 ? 1 : n < 10000 ? 100 : 1000) {
                    String k = norm(f.format((double) n, rules), loc);
                    if (k.isEmpty() || Character.isDigit(k.charAt(0))) continue;
                    if (!m.containsKey(k)) m.put(k, n);
                    longest = Math.max(longest, k.split(" ").length);
                }
            }
            tableLang = lang;
            table = m;
            return m;
        }

        /* how ICU and a keyboard may differ: capitals, hyphens, commas, ICU's invisible soft hyphens */
        private static String norm(String s, Locale loc) {
            return s.replace("­", "").replace('-', ' ').replace(",", " ").toLowerCase(loc).trim().replaceAll("\\s+", " ");
        }

        static synchronized String digits(String text, String lang) {
            Map<String, Integer> m = table(lang);
            Locale loc = Locale.forLanguageTag(lang);
            String[] w = text.trim().split("\\s+");
            StringBuilder out = new StringBuilder();
            boolean changed = false;
            for (int i = 0; i < w.length; ) {
                int took = 0;
                Integer val = null;
                for (int j = Math.min(w.length, i + longest); j > i; j--) { /* the longest run first */
                    StringBuilder run = new StringBuilder(w[i]);
                    for (int k = i + 1; k < j; k++) run.append(' ').append(w[k]);
                    Integer v = m.get(norm(run.toString(), loc));
                    /* a lone round word is left as written: it is often part of a title ("cien", "mille") */
                    if (v != null && (j - i > 1 || v % 100 != 0)) { val = v; took = j - i; break; }
                }
                if (out.length() > 0) out.append(' ');
                if (val != null) { out.append(val.intValue()); i += took; changed = true; }
                else out.append(w[i++]);
            }
            return changed ? out.toString() : text;
        }
    }
}
