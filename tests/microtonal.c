/* The SCALE menu, keyboard mappings, arpeggiator and saved pitches in both sequencers. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "../core/internal.h"

static int fails;
#define CHECK(c, what) do { if (!(c)) { fails++; printf("FAIL line %d: %s\n", __LINE__, what); } } while (0)

static void render(int blocks)
{
    int32_t out[2 * CTRL];
    while (blocks-- > 0)
        h1_render(out, CTRL);
}

static void tap(int button)
{
    h1_button(button, 1);
    h1_button(button, 0);
    render(2);
}

static int sounding(f32 pitch)
{
    int i;
    for (i = 0; i < NVOICE; i++)
        if (voices[i].gate && voices[i].target == pitch)
            return 1;
    return 0;
}

static void check_catalog(void)
{
    static const char *const names[] = {
        "15-EDO", "17-EDO", "19-EDO", "22-EDO", "24-EDO", "31-EDO",
        "RAST", "SUZNAK", "HIJAZ", "BAYATI", "CHOURI", "SABA", "HOUZAM",
        "USSAK", "SHUR", "TODI", "DARBRI", "SLNDRO", "PELOG",
        "PYTH", "MESO", "WERCK3", "JUST", "JMIN", "JCHR", "JPENT", "JMPENT", "HARM",
        "PARTCH", "WTP", "ALBION", "WORLDS", "REVEL", "ALPHA", "BP-13"
    };
    int scale, key;
    h1_init(48000);
    tap(H1_BTN_SEL);
    h1_encoder(H1_ENC_K2, SCALE_15_EDO);
    CHECK(SCALE_COUNT - SCALE_15_EDO == sizeof names / sizeof names[0], "the 35 agreed menu entries");
    for (scale = SCALE_15_EDO; scale < SCALE_COUNT; scale++) {
        const char *text;
        uint32_t pitches = 0;
        Note first = panel_note(0), second = panel_note(1);
        h1_control(H1_ENC_K2, 0, 0, 0, &text);
        CHECK(!strcmp(text, names[scale - SCALE_15_EDO]), "each SCALE name is in the agreed order");
        for (key = 0; key < H1_NKEYS; key++)
            pitches += panel_note(key) != NOTE_NONE;
        CHECK(pitches == H1_NKEYS && first != second, "every layout plays all keys at the middle register");
        h1_encoder(H1_ENC_K1, 1);
        CHECK(note_units(panel_note(1)) - note_units(second) == PITCH_UNIT, "ROOT transposes each tuning");
        h1_encoder(H1_ENC_K1, -1);
        h1_encoder(H1_ENC_K2, 1);
    }

    st.keys[1] = SCALE_19_EDO;
    CHECK(fabsf(note_pitch(panel_note(1)) - 12.0f / 19.0f - 48.0f) < 0.002f, "19-EDO has real 19th-octave steps");
    CHECK(note_pitch(panel_note(19)) == 60.0f, "19-EDO has an exact octave on the twentieth key");
    st.keys[1] = SCALE_31_EDO;
    st.octave = 1;
    CHECK(note_pitch(panel_note(4)) == 60.0f, "OCT+ reaches the next group of degrees in 31-EDO");
    st.octave = 0;
    st.keys[1] = SCALE_WTP;
    CHECK(note_pitch(panel_note(5)) < note_pitch(panel_note(4)), "WTP retains Young's original key order");
    st.keys[1] = SCALE_REVEL;
    CHECK(fabsf(note_pitch(panel_note(1)) - 48.0f + 12.0f * log2f(64.0f / 63.0f)) < 0.002f,
          "REVEL keeps the 64:63 comma in the original key order");
    st.keys[1] = SCALE_BP13;
    CHECK(fabsf(note_pitch(panel_note(13)) - note_pitch(panel_note(0)) - 12.0f * log2f(3.0f)) < 0.002f,
          "BP-13 repeats at the twelfth");
}

static void check_keys(void)
{
    h1_init(48000);
    tap(H1_BTN_HOME);
    tap(H1_BTN_SEL);
    h1_encoder(H1_ENC_K2, SCALE_24_EDO);
    CHECK(h1_page() == PG_KEYS && st.keys[1] == SCALE_24_EDO, "SCALE selects 24-EDO");

    h1_key(0, 1);
    h1_key(1, 1);
    h1_key(24, 1);
    render(2);
    CHECK(sounding(48.0f) && sounding(48.5f) && sounding(60.0f), "adjacent keys and the octave");
    CHECK(h1_key_leds() == (3u | (1u << 24)), "each played degree lights its own key");
    h1_key(0, 0);
    render(2);
    CHECK(!sounding(48.0f) && sounding(48.5f), "adjacent keys release independently");
    h1_encoder(H1_ENC_K2, -SCALE_24_EDO);
    h1_key(1, 0);
    h1_key(24, 0);
    render(2);
    CHECK(!sounding(48.5f) && !sounding(60.0f), "keys release after changing the scale");

    h1_encoder(H1_ENC_K2, SCALE_24_EDO);
    h1_encoder(H1_ENC_K1, 2);
    tap(H1_BTN_OCTUP);
    h1_key(1, 1);
    h1_midi(0x90, 62, 100);
    render(2);
    CHECK(sounding(62.5f) && sounding(62.0f), "ROOT and OCT move the panel while USB MIDI keeps its pitch");
    h1_key(1, 0);
    h1_midi(0x80, 62, 0);
    render(2);
}

static void check_arp(void)
{
    int i, next = 0;
    Vis snapshot;
    uint32_t last;
    const f32 expected[] = {48.5f, 49.0f, 60.5f, 61.0f};
    h1_init(48000);
    st.keys[1] = SCALE_24_EDO;
    st.ip[0].arp[0] = 1;    /* UP */
    st.ip[0].arp[2] = 2;    /* two octaves */
    eng_snapshot(&snapshot);
    last = snapshot.hand;
    h1_key(2, 1);
    h1_key(1, 1);
    for (i = 0; i < 4000 && next < 4; i++) {
        render(1);
        eng_snapshot(&snapshot);
        if (snapshot.hand != last) {
            CHECK(snapshot.hand_pitch == expected[next++], "ARP sorts by pitch and preserves the quarter tone");
            last = snapshot.hand;
        }
    }
    CHECK(next == 4, "ARP plays both octaves");
    h1_key(1, 0);
    h1_key(2, 0);
    render(2);
}

static void check_hold(void)
{
    h1_init(48000);
    st.keys[1] = SCALE_24_EDO;
    st.keys[3] = 1;
    h1_key(1, 1);
    h1_key(1, 0);
    render(2);
    CHECK(sounding(48.5f), "HOLD keeps a quarter tone after the key is released");
    h1_key(0, 1);
    render(2);
    CHECK(sounding(48.0f) && !sounding(48.5f), "the next gesture replaces the held quarter tone");
    h1_key(0, 0);
    render(2);

    st.keys[3] = 0;
    opt[OPT_PEDAL] = 1;
    h1_midi(0xB0, 64, 127);
    h1_key(1, 1);
    h1_key(1, 0);
    render(2);
    CHECK(sounding(48.5f), "the sustain pedal keeps a quarter tone after the key is released");
    h1_midi(0xB0, 64, 0);
    render(2);
    CHECK(!sounding(48.5f), "the pedal releases the sustained quarter tone");
}

static void check_step(void)
{
    uint8_t state[sizeof(H1State)];
    uint32_t size;
    const void *saved;
    f32 second;
    h1_init(48000);
    st.keys[1] = SCALE_19_EDO;
    second = note_pitch(panel_note(1));
    st.seq[0] = SEQ_STEP;
    tap(H1_BTN_REC);
    h1_key(0, 1);
    h1_key(1, 1);
    render(2);
    h1_key(0, 0);
    h1_key(1, 0);
    render(2);
    tap(H1_BTN_REC);
    saved = h1_state(&size);
    memcpy(state, saved, size);
    h1_init(48000);
    CHECK(h1_state_load(state, size) == 0 && st.keys[1] == SCALE_19_EDO, "the saved scale loads");
    st.keys[0] = 2;
    st.keys[1] = SCALE_CHROM;
    tap(H1_BTN_PLAY);
    CHECK(sounding(48.0f) && sounding(second), "a saved step keeps both pitches when SCALE and ROOT change");
}

static void check_loop(int layers)
{
    uint8_t loop[H1_LOOP_MAX];
    uint32_t size;
    const void *saved;
    f32 second;
    h1_init(48000);
    st.keys[1] = SCALE_REVEL;
    second = note_pitch(panel_note(1));
    st.seq[6] = (uint8_t)layers;
    tap(H1_BTN_REC);
    h1_key(0, 1);
    h1_key(1, 1);
    render(230);
    h1_key(0, 0);
    h1_key(1, 0);
    render(2);
    tap(H1_BTN_REC);
    saved = h1_loop(&size);
    memcpy(loop, saved, size);
    CHECK(loop[4] == 4, "a loop with fractional pitches uses version 4");
    h1_init(48000);
    st.seq[6] = (uint8_t)layers;
    CHECK(h1_loop_load(loop, size) == 0, "the microtonal loop loads");
    tap(H1_BTN_PLAY);
    CHECK(sounding(48.0f) && sounding(second), "a saved loop keeps both pitches with a different scale");
    render(300);
    CHECK(!sounding(48.0f) && !sounding(second), "both notes end during playback");
}

static void check_saved_pitch_format(void)
{
    uint8_t record[H1_LOOP_MAX + H1_SONG_MAX], old_state[H1_VERSION_9_SIZE];
    Note pitches[NSNOTE];
    uint32_t size, song_size;
    const void *saved;
    int i;

    h1_init(48000);
    for (i = 0; i < NSNOTE; i++) {
        int units = i == NSNOTE - 1 ? PITCH_MAX : i * PITCH_UNIT + i * 31 + 1;
        pitches[i] = note_from_units(units);
        step_note_set(0, i, pitches[i]);
    }
    saved = h1_loop(&size);
    memcpy(record, saved, size);
    saved = h1_song(&song_size);
    memcpy(record + size, saved, song_size);
    h1_init(48000);
    CHECK(h1_loop_load(record, size + song_size) == 0, "the ring's saved song loads");
    for (i = 0; i < NSNOTE; i++)
        CHECK(step_note_get(0, i) == pitches[i], "each packed slot keeps all of its pitch bits");

    saved = h1_state(&size);
    memcpy(old_state, saved, sizeof old_state);
    old_state[offsetof(H1State, version)] = 9;
    old_state[offsetof(H1State, keys) + 1] = 8;    /* the first 24-EDO prototype */
    old_state[offsetof(H1State, steps)] = 128 + 48 + 1;
    h1_init(48000);
    CHECK(h1_state_load(old_state, sizeof old_state) == 0, "the v9 prototype state loads");
    CHECK(st.keys[1] == SCALE_24_EDO && note_pitch(step_note_get(0, 0)) == 48.5f,
          "the older 24-EDO index and quarter-tone step map to the new format");
}

int main(void)
{
    check_catalog();
    check_keys();
    check_arp();
    check_hold();
    check_step();
    check_loop(0);
    check_loop(1);
    check_saved_pitch_format();
    printf("microtonal: %d failed\n", fails);
    return fails != 0;
}
