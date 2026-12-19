/* Keyboard pitches. Intervals are in hundredths of a cent; the engine's note
 * IDs store the resulting absolute pitch to the nearest 1/256 semitone. */
#include "internal.h"

const char *const scale_names[SCALE_COUNT] = {
    "CHROM", "MAJOR", "MINOR", "PENTA", "MPENT", "BLUES", "DORIAN", "WHOLE",
    "15-EDO", "17-EDO", "19-EDO", "22-EDO", "24-EDO", "31-EDO",
    "RAST", "SUZNAK", "HIJAZ", "BAYATI", "CHOURI", "SABA", "HOUZAM",
    "USSAK", "SHUR", "TODI", "DARBRI", "SLNDRO", "PELOG",
    "PYTH", "MESO", "WERCK3", "JUST", "JMIN", "JCHR", "JPENT", "JMPENT", "HARM",
    "PARTCH", "WTP", "ALBION", "WORLDS", "REVEL", "ALPHA", "BP-13"
};

/* Maqam keyboard realizations in 24-EDO. Rast and Hijaz use the upper Rast variant;
 * Bayati ends in Nahawand, Saba ends in 'Ajam. See docs/TUNINGS.md. */
static const int32_t rast[] = {
    0, 20000, 35000, 50000, 70000, 90000, 105000
};

static const int32_t suznak[] = {
    0, 20000, 35000, 50000, 70000, 80000, 110000
};

static const int32_t hijaz[] = {
    0, 10000, 40000, 50000, 70000, 85000, 100000
};

static const int32_t bayati[] = {
    0, 15000, 30000, 50000, 70000, 80000, 100000
};

static const int32_t chouri[] = {
    0, 15000, 30000, 50000, 60000, 90000, 100000
};

static const int32_t saba[] = {
    0, 15000, 30000, 40000, 70000, 80000, 100000
};

static const int32_t houzam[] = {
    0, 15000, 35000, 45000, 75000, 85000, 105000
};

/* Ussak uses the Arel–Ezgi–Uzdilek koma notation. Shur uses the lowered fifth.
 * Todi and Darbari are keyboard approximations from the lower shruti positions. */
static const int32_t ussak[] = {
    0, 18113, 29434, 49811, 70189, 79245, 99623
};

static const int32_t shur[] = {
    0, 15000, 30000, 50000, 65000, 80000, 100000
};

static const int32_t todi[] = {
    0, 9022, 29413, 59022, 70196, 79218, 108827
};

static const int32_t darbari[] = {
    0, 20391, 29413, 49804, 70196, 79218, 99609
};

/* Polansky's Kanjut Mesem measurements, with their measured repeat intervals.
 * Pelog uses the pathet barang subset (P2, P3, P5, P6, P7). */
static const int32_t slendro[] = {
    0, 25200, 49000, 73100, 96700
};

static const int32_t pelog[] = {
    0, 14100, 55300, 66800, 84000
};

/* Pythagorean and quarter-comma meantone, fifth chain from E-flat to G-sharp.
 * Werckmeister III narrows C-G, G-D, D-A and B-F-sharp by a quarter Pythagorean comma. */
static const int32_t pyth[] = {
    0, 11369, 20391, 29413, 40782, 49804, 61173, 70196, 81564, 90587,
    99609, 110978
};

static const int32_t meso[] = {
    0, 7605, 19316, 31026, 38631, 50342, 57947, 69658, 77263, 88974,
    100684, 108289
};

static const int32_t werck[] = {
    0, 9022, 19218, 29413, 39022, 49804, 58827, 69609, 79218, 88827,
    99609, 109218
};

/* Five-limit keyboard scales. HARM uses partials 8 through 15 of one fundamental. */
static const int32_t just[] = {
    0, 20391, 38631, 49804, 70196, 88436, 108827
};

static const int32_t jmin[] = {
    0, 20391, 31564, 49804, 70196, 81369, 101760
};

static const int32_t jchr[] = {
    0, 11173, 20391, 31564, 38631, 49804, 59022, 70196, 81369, 88436,
    101760, 108827
};

static const int32_t jpent[] = {
    0, 20391, 38631, 70196, 88436
};

static const int32_t jmpent[] = {
    0, 31564, 49804, 70196, 101760
};

static const int32_t harm[] = {
    0, 20391, 38631, 55132, 70196, 84053, 96883, 108827
};

/* Published just-intonation pitch sets. WTP and REVEL preserve the original key order
 * from E-flat and F respectively, including the notes that sound out of ascending order. */
static const int32_t partch[] = {
    0, 2151, 5327, 8447, 11173, 15064, 16500, 18240, 20391, 23117,
    26687, 29413, 31564, 34741, 38631, 41751, 43508, 47078, 49804, 51955,
    55132, 58251, 61749, 64868, 68045, 70196, 72922, 76492, 78249, 81369,
    85259, 88436, 90587, 93313, 96883, 99609, 101760, 103500, 104936, 108827,
    111553, 114673, 117849
};

static const int32_t wtp[] = {
    0, 17665, 20391, 23961, 47078, 44352, 67469, 70196, 73765, 96883,
    94156, 117274
};

static const int32_t albion[] = {
    0, 11173, 20391, 31564, 38631, 49804, 60978, 70196, 81369, 88436,
    99609, 108827
};

/* Harrison's published 34-pitch seven-limit collection, used as the playable gamut
 * because the two pedal positions of the original Harmonic Piano are undocumented here. */
static const int32_t worlds[] = {
    0, 6296, 9218, 11173, 14095, 20391, 23117, 26687, 29413, 31564,
    32335, 38631, 40782, 43508, 47078, 49804, 56101, 59022, 60978, 63899,
    70196, 72922, 76492, 79218, 81369, 87665, 88436, 90587, 93313, 96883,
    99609, 108827, 110978, 113704
};

static const int32_t revel[] = {
    0, -2726, 20391, 17665, 40782, 47078, 61173, 70196, 67469, 90587,
    96883, 110978
};

enum { OCTAVE = 120000 };
typedef struct Tuning {
    const int32_t *offsets;
    int period, degrees;
} Tuning;

#define TABLE(notes, period) {notes, period, sizeof notes / sizeof notes[0]}
static const Tuning tunings[SCALE_COUNT] = {
    [SCALE_15_EDO] = {0, OCTAVE, 15}, [SCALE_17_EDO] = {0, OCTAVE, 17},
    [SCALE_19_EDO] = {0, OCTAVE, 19}, [SCALE_22_EDO] = {0, OCTAVE, 22},
    [SCALE_24_EDO] = {0, OCTAVE, 24}, [SCALE_31_EDO] = {0, OCTAVE, 31},
    [SCALE_RAST] = TABLE(rast, OCTAVE),
    [SCALE_SUZNAK] = TABLE(suznak, OCTAVE),
    [SCALE_HIJAZ] = TABLE(hijaz, OCTAVE),
    [SCALE_BAYATI] = TABLE(bayati, OCTAVE),
    [SCALE_CHOURI] = TABLE(chouri, OCTAVE),
    [SCALE_SABA] = TABLE(saba, OCTAVE),
    [SCALE_HOUZAM] = TABLE(houzam, OCTAVE),
    [SCALE_USSAK] = TABLE(ussak, OCTAVE),
    [SCALE_SHUR] = TABLE(shur, OCTAVE),
    [SCALE_TODI] = TABLE(todi, OCTAVE),
    [SCALE_DARBARI] = TABLE(darbari, OCTAVE),
    [SCALE_SLENDRO] = TABLE(slendro, 122000),
    [SCALE_PELOG] = TABLE(pelog, 122700),
    [SCALE_PYTH] = TABLE(pyth, OCTAVE),
    [SCALE_MESO] = TABLE(meso, OCTAVE),
    [SCALE_WERCK3] = TABLE(werck, OCTAVE),
    [SCALE_JUST] = TABLE(just, OCTAVE),
    [SCALE_JMIN] = TABLE(jmin, OCTAVE),
    [SCALE_JCHR] = TABLE(jchr, OCTAVE),
    [SCALE_JPENT] = TABLE(jpent, OCTAVE),
    [SCALE_JMPENT] = TABLE(jmpent, OCTAVE),
    [SCALE_HARM] = TABLE(harm, OCTAVE),
    [SCALE_PARTCH] = TABLE(partch, OCTAVE),
    [SCALE_WTP] = TABLE(wtp, OCTAVE),
    [SCALE_ALBION] = TABLE(albion, OCTAVE),
    [SCALE_WORLDS] = TABLE(worlds, OCTAVE),
    [SCALE_REVEL] = TABLE(revel, OCTAVE),
    [SCALE_ALPHA] = {0, 7800, 1},
    [SCALE_BP13] = {0, 190196, 13},
};
#undef TABLE

/* The original eight modes still snap the piano keyboard to a subset of 12-EDO. */
static const uint16_t scale_masks[] = {0xFFF, 0xAB5, 0x5AD, 0x295, 0x4A9, 0x4E9, 0x6AD, 0x555};

static int scale_snap(int note, int scale, int root)
{
    uint32_t mask = scale_masks[scale];
    int i;
    for (i = 0; i < 12; i++)
        if (mask & (1u << ((note - i - root + 24) % 12)))
            return note - i;
    return note;
}

static int to_units(int cents)
{
    return (cents * PITCH_UNIT + (cents < 0 ? -5000 : 5000)) / 10000;
}

static int register_cents(int scale)
{
    if (scale < SCALE_15_EDO || scale >= SCALE_COUNT)
        return OCTAVE;
    return scale == SCALE_ALPHA ? 15 * tunings[scale].period : tunings[scale].period;
}

int scale_register(int scale)
{
    return to_units(register_cents(scale));
}

/* For dense tunings OCT moves the keyboard window 27 degrees at a time.
 * The arpeggiator always uses the tuning's register interval. */
static int key_degree(int key, const Tuning *tuning)
{
    return key + (tuning->degrees > H1_NKEYS ? H1_NKEYS * st.octave : 0);
}

Note panel_note(int key)
{
    int scale = st.keys[1], root = st.keys[0] % 12, transpose = opt[OPT_TRANS] - TRANS_MID;
    int degree, position, period, cents, base;
    const Tuning *t;
    if (scale < SCALE_15_EDO || scale >= SCALE_COUNT)
        return (Note)iclamp(scale_snap(53 + key + 12 * st.octave, scale < SCALE_COUNT ? scale : 0, root)
                           + transpose, 0, 127);
    t = &tunings[scale];
    degree = key_degree(key, t);
    position = (degree % t->degrees + t->degrees) % t->degrees;
    period = (degree - position) / t->degrees;
    cents = t->offsets ? t->offsets[position] : (position * t->period + t->degrees / 2) / t->degrees;
    cents += period * t->period;
    if (t->degrees <= H1_NKEYS)
        cents += st.octave * register_cents(scale);
    base = (scale == SCALE_BP13 ? 36 : 48) + root + transpose;
    return note_from_units(base * PITCH_UNIT + to_units(cents));
}

uint32_t scale_key_lights(void)
{
    int scale = st.keys[1], root = st.keys[0] % 12, k;
    uint32_t mask = 0;
    for (k = 0; k < H1_NKEYS; k++) {
        int n = 53 + k + 12 * st.octave, lit;
        if (scale >= SCALE_15_EDO && scale < SCALE_COUNT) {
            const Tuning *t = &tunings[scale];
            int degrees = scale == SCALE_ALPHA ? 15 : t->degrees;
            lit = key_degree(k, t) % degrees == 0 && panel_note(k) != NOTE_NONE;
        } else if (scale > SCALE_CHROM && scale <= SCALE_WHOLE)
            lit = scale_snap(n, scale, root) == n;
        else
            lit = n % 12 == root;
        if (lit)
            mask |= 1u << k;
    }
    return mask;
}
