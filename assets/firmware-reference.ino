#include <WiFi.h>
#include <WebServer.h>
#define IR_SEND_PIN 26
#include <IRremote.hpp>

const int IR_SENSOR = 27;
const bool SENSOR_ACTIVE_LOW = true;
const unsigned long SENSOR_DEBOUNCE_MS = 70;
int sensorRaw = HIGH, sensorStable = HIGH;
unsigned long sensorChanged = 0, sensorResume = 0;
bool sensorReady = false;
void updateSensor(){
    unsigned long now=millis();
    if((int32_t)(now-sensorResume)<0) return;
    if(sensorResume!=0){sensorResume=0;sensorRaw=digitalRead(IR_SENSOR);sensorChanged=now;}
    int v=digitalRead(IR_SENSOR);
    if(v!=sensorRaw){sensorRaw=v;sensorChanged=now;}
    if(now-sensorChanged>=SENSOR_DEBOUNCE_MS){sensorStable=sensorRaw;sensorReady=true;}
}
const char* ssid = "SmartRemoteX";
const char* password = "SmartRemote123";
WebServer server(80);

// PROFILE SELECTORS: custom slots are not preloaded model databases.
struct Profile { const char* device; const char* brand; const char* model; const char* id; };
const Profile profiles[] = {
    {"DTH", "AccessMedia", "ThinBox (RC5)", "dth_thinbox"},
    {"FAN", "Atomberg", "Erica Meta / matching IR family", "fan_atomberg"},
    {"SOUND", "Creative", "Stage", "sound_creative"},
    {"SOUND", "Hisense", "HS215", "sound_hisense"},
    {"SOUND", "JBL", "Cinema SB120", "sound_jbl"},
    {"SOUND", "Hitachi", "HSB40B16", "sound_hitachi"},
    {"SOUND", "JVC", "THBY370A", "sound_jvc"},
    {"SOUND", "Klipsch", "Soundbar (matching NEC family)", "sound_klipsch"},
    {"AC", "LG", "6711A20083V / TS-H122ERM1 (remote)", "ac_lg_6711"},

    {"TV", "Samsung", "Samsung legacy IR example", "tv_samsung"},
    {"TV", "LG", "LG NEC example", "tv_lg"},
    {"TV", "Sony", "Sony SIRC 12-bit example", "tv_sony"},
    {"TV", "Samsung", "Custom model (enter exact model)", "tv_samsung_custom"},
    {"TV", "LG", "Custom model (enter exact model)", "tv_lg_custom"},
    {"TV", "Sony", "Custom model (enter exact model)", "tv_sony_custom"},
    {"TV", "Panasonic", "Custom model (enter exact model)", "tv_panasonic_custom"},
    {"TV", "TCL", "Custom model (enter exact model)", "tv_tcl_custom"},
    {"TV", "Mi / Xiaomi", "Custom model (enter exact model)", "tv_mixiaomi_custom"},
    {"TV", "OnePlus", "Custom model (enter exact model)", "tv_oneplus_custom"},
    {"TV", "Hisense", "Custom model (enter exact model)", "tv_hisense_custom"},
    {"TV", "Other", "Custom model (enter exact model)", "tv_other_custom"},
    {"AC", "Daikin", "Custom model (enter exact model)", "ac_daikin"},
    {"AC", "Voltas", "Custom model (enter exact model)", "ac_voltas"},
    {"AC", "LG", "Custom model (enter exact model)", "ac_lg"},
    {"AC", "Samsung", "Custom model (enter exact model)", "ac_samsung"},
    {"AC", "Blue Star", "Custom model (enter exact model)", "ac_bluestar"},
    {"AC", "Hitachi", "Custom model (enter exact model)", "ac_hitachi"},
    {"AC", "Panasonic", "Custom model (enter exact model)", "ac_panasonic"},
    {"AC", "Carrier", "Custom model (enter exact model)", "ac_carrier"},
    {"AC", "Lloyd", "Custom model (enter exact model)", "ac_lloyd"},
    {"AC", "Godrej", "Custom model (enter exact model)", "ac_godrej"},
    {"AC", "Whirlpool", "Custom model (enter exact model)", "ac_whirlpool"},
    {"AC", "Mitsubishi Electric", "Custom model (enter exact model)", "ac_mitsubishielectric"},
    {"AC", "Haier", "Custom model (enter exact model)", "ac_haier"},
    {"AC", "Other", "Custom model (enter exact model)", "ac_other"},
    {"DTH", "Generic", "Custom IR set-top box", "dth_custom"},
    {"FAN", "Generic", "Custom IR fan", "fan_custom"},
    {"SOUND", "Generic", "Custom IR soundbar", "sound_custom"},
};

// EDITABLE SIGNALS: P_CUSTOM is a placeholder NEC frame, NOT a known appliance code.
// Replace P_CUSTOM with P_NEC/P_SAMSUNG/P_SONY/P_RAW/P_RC5 and correct values.
// Custom signals transmit on every press; they are not verified appliance commands.
// Edit the protocol/address/command in the matching profile and button row.
// Keep real-code repeats at zero to avoid repeated power/channel actions.
const uint8_t NEC_REPEATS = 0;
const uint8_t CUSTOM_REPEATS = 2;
// For custom slots, change model label above to the exact supported model.
// RAW timings in microseconds, starting with a mark; use a complete captured frame.
// Example syntax: const uint16_t myRaw[] = { ...actual timings... };
// Replace nullptr with myRaw and 0 length with sizeof(myRaw)/sizeof(myRaw[0]).
// AC presets replay complete fixed states, not a dynamic AC state encoder.
enum Protocol { P_NEC, P_SAMSUNG, P_SONY, P_RAW, P_RC5, P_LG_STATE, P_LG_FIXED, P_CUSTOM };
struct IRCode {
    const char* profile; const char* action; bool enabled; Protocol protocol;
    uint16_t address; uint16_t command; const uint16_t* raw; uint16_t length; uint8_t khz;
};
// Database sources and compatibility notes: see SOURCES.txt.
const IRCode codes[] = {

    // DTH | dth_thinbox
    {"dth_thinbox", "POWER", true, P_RC5, 0x001F, 0x003D, nullptr, 0, 38},
    {"dth_thinbox", "VOL_UP", true, P_RC5, 0x001F, 0x0035, nullptr, 0, 38},
    {"dth_thinbox", "MUTE", true, P_RC5, 0x001F, 0x003B, nullptr, 0, 38},
    {"dth_thinbox", "CH_UP", true, P_RC5, 0x001F, 0x0032, nullptr, 0, 38},
    {"dth_thinbox", "VOL_DOWN", true, P_RC5, 0x001F, 0x0036, nullptr, 0, 38},
    {"dth_thinbox", "MENU", true, P_RC5, 0x001F, 0x000F, nullptr, 0, 38},
    {"dth_thinbox", "CH_DOWN", true, P_RC5, 0x001F, 0x0037, nullptr, 0, 38},
    {"dth_thinbox", "UP", true, P_RC5, 0x001F, 0x0020, nullptr, 0, 38},
    {"dth_thinbox", "LEFT", true, P_RC5, 0x001F, 0x0011, nullptr, 0, 38},
    {"dth_thinbox", "OK", true, P_RC5, 0x001F, 0x0025, nullptr, 0, 38},
    {"dth_thinbox", "RIGHT", true, P_RC5, 0x001F, 0x0010, nullptr, 0, 38},
    {"dth_thinbox", "DOWN", true, P_RC5, 0x001F, 0x0021, nullptr, 0, 38},
    {"dth_thinbox", "HOME", true, P_CUSTOM, 0x6E00, 0x0D, nullptr, 0, 38},
    {"dth_thinbox", "BACK", true, P_RC5, 0x001F, 0x003A, nullptr, 0, 38},
    {"dth_thinbox", "SOURCE", true, P_CUSTOM, 0x6E00, 0x0F, nullptr, 0, 38},
    {"dth_thinbox", "INFO", true, P_RC5, 0x001F, 0x000D, nullptr, 0, 38},
    {"dth_thinbox", "EXIT", true, P_RC5, 0x001F, 0x0030, nullptr, 0, 38},
    {"dth_thinbox", "NUM_0", true, P_RC5, 0x001F, 0x0000, nullptr, 0, 38},
    {"dth_thinbox", "NUM_1", true, P_RC5, 0x001F, 0x0001, nullptr, 0, 38},
    {"dth_thinbox", "NUM_2", true, P_RC5, 0x001F, 0x0002, nullptr, 0, 38},
    {"dth_thinbox", "NUM_3", true, P_RC5, 0x001F, 0x0003, nullptr, 0, 38},
    {"dth_thinbox", "NUM_4", true, P_RC5, 0x001F, 0x0004, nullptr, 0, 38},
    {"dth_thinbox", "NUM_5", true, P_RC5, 0x001F, 0x0005, nullptr, 0, 38},
    {"dth_thinbox", "NUM_6", true, P_RC5, 0x001F, 0x0006, nullptr, 0, 38},
    {"dth_thinbox", "NUM_7", true, P_RC5, 0x001F, 0x0007, nullptr, 0, 38},
    {"dth_thinbox", "NUM_8", true, P_RC5, 0x001F, 0x0008, nullptr, 0, 38},
    {"dth_thinbox", "NUM_9", true, P_RC5, 0x001F, 0x0009, nullptr, 0, 38},

    // FAN | fan_atomberg
    {"fan_atomberg", "POWER", true, P_NEC, 0xF300, 0x0091, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_1", true, P_NEC, 0xF300, 0x008B, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_2", true, P_NEC, 0xF300, 0x0090, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_3", true, P_NEC, 0xF300, 0x008A, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_4", true, P_NEC, 0xF300, 0x0093, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_5", true, P_NEC, 0xF300, 0x0088, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_6", true, P_CUSTOM, 0x6E01, 0x07, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_UP", true, P_CUSTOM, 0x6E01, 0x08, nullptr, 0, 38},
    {"fan_atomberg", "SPEED_DOWN", true, P_CUSTOM, 0x6E01, 0x09, nullptr, 0, 38},
    {"fan_atomberg", "SWING", true, P_CUSTOM, 0x6E01, 0x0A, nullptr, 0, 38},
    {"fan_atomberg", "BOOST", true, P_NEC, 0xF300, 0x008F, nullptr, 0, 38},
    {"fan_atomberg", "SLEEP", true, P_NEC, 0xF300, 0x008E, nullptr, 0, 38},
    {"fan_atomberg", "TIMER", true, P_NEC, 0xF300, 0x0096, nullptr, 0, 38},

    // SOUND | sound_creative
    {"sound_creative", "POWER", true, P_NEC, 0x0020, 0x0009, nullptr, 0, 38},
    {"sound_creative", "VOL_UP", true, P_NEC, 0x0020, 0x0006, nullptr, 0, 38},
    {"sound_creative", "MUTE", true, P_NEC, 0x0020, 0x001E, nullptr, 0, 38},
    {"sound_creative", "VOL_DOWN", true, P_NEC, 0x0020, 0x0007, nullptr, 0, 38},
    {"sound_creative", "BASS_UP", true, P_CUSTOM, 0x6E02, 0x05, nullptr, 0, 38},
    {"sound_creative", "BASS_DOWN", true, P_CUSTOM, 0x6E02, 0x06, nullptr, 0, 38},
    {"sound_creative", "TREBLE_UP", true, P_CUSTOM, 0x6E02, 0x07, nullptr, 0, 38},
    {"sound_creative", "TREBLE_DOWN", true, P_CUSTOM, 0x6E02, 0x08, nullptr, 0, 38},
    {"sound_creative", "SOURCE", true, P_CUSTOM, 0x6E02, 0x09, nullptr, 0, 38},
    {"sound_creative", "HDMI", true, P_CUSTOM, 0x6E02, 0x0A, nullptr, 0, 38},
    {"sound_creative", "OPTICAL", true, P_CUSTOM, 0x6E02, 0x0B, nullptr, 0, 38},
    {"sound_creative", "BT_INPUT", true, P_CUSTOM, 0x6E02, 0x0C, nullptr, 0, 38},
    {"sound_creative", "MOVIE", true, P_CUSTOM, 0x6E02, 0x0D, nullptr, 0, 38},
    {"sound_creative", "MUSIC", true, P_CUSTOM, 0x6E02, 0x0E, nullptr, 0, 38},
    {"sound_creative", "PLAY_PAUSE", true, P_CUSTOM, 0x6E02, 0x0F, nullptr, 0, 38},
    {"sound_creative", "PREV", true, P_CUSTOM, 0x6E02, 0x10, nullptr, 0, 38},
    {"sound_creative", "NEXT", true, P_CUSTOM, 0x6E02, 0x11, nullptr, 0, 38},

    // SOUND | sound_hisense
    {"sound_hisense", "POWER", true, P_NEC, 0x0004, 0x0020, nullptr, 0, 38},
    {"sound_hisense", "VOL_UP", true, P_NEC, 0x0004, 0x0022, nullptr, 0, 38},
    {"sound_hisense", "MUTE", true, P_NEC, 0x0004, 0x0021, nullptr, 0, 38},
    {"sound_hisense", "VOL_DOWN", true, P_NEC, 0x0004, 0x0023, nullptr, 0, 38},
    {"sound_hisense", "BASS_UP", true, P_CUSTOM, 0x6E03, 0x05, nullptr, 0, 38},
    {"sound_hisense", "BASS_DOWN", true, P_CUSTOM, 0x6E03, 0x06, nullptr, 0, 38},
    {"sound_hisense", "TREBLE_UP", true, P_CUSTOM, 0x6E03, 0x07, nullptr, 0, 38},
    {"sound_hisense", "TREBLE_DOWN", true, P_CUSTOM, 0x6E03, 0x08, nullptr, 0, 38},
    {"sound_hisense", "SOURCE", true, P_CUSTOM, 0x6E03, 0x09, nullptr, 0, 38},
    {"sound_hisense", "HDMI", true, P_CUSTOM, 0x6E03, 0x0A, nullptr, 0, 38},
    {"sound_hisense", "OPTICAL", true, P_CUSTOM, 0x6E03, 0x0B, nullptr, 0, 38},
    {"sound_hisense", "BT_INPUT", true, P_CUSTOM, 0x6E03, 0x0C, nullptr, 0, 38},
    {"sound_hisense", "MOVIE", true, P_CUSTOM, 0x6E03, 0x0D, nullptr, 0, 38},
    {"sound_hisense", "MUSIC", true, P_CUSTOM, 0x6E03, 0x0E, nullptr, 0, 38},
    {"sound_hisense", "PLAY_PAUSE", true, P_NEC, 0x0004, 0x0034, nullptr, 0, 38},
    {"sound_hisense", "PREV", true, P_CUSTOM, 0x6E03, 0x10, nullptr, 0, 38},
    {"sound_hisense", "NEXT", true, P_CUSTOM, 0x6E03, 0x11, nullptr, 0, 38},

    // SOUND | sound_jbl
    {"sound_jbl", "POWER", true, P_NEC, 0xBD02, 0x0053, nullptr, 0, 38},
    {"sound_jbl", "VOL_UP", true, P_NEC, 0xBD02, 0x0026, nullptr, 0, 38},
    {"sound_jbl", "MUTE", true, P_NEC, 0xBD02, 0x00AD, nullptr, 0, 38},
    {"sound_jbl", "VOL_DOWN", true, P_NEC, 0xBD02, 0x0028, nullptr, 0, 38},
    {"sound_jbl", "BASS_UP", true, P_CUSTOM, 0x6E04, 0x05, nullptr, 0, 38},
    {"sound_jbl", "BASS_DOWN", true, P_CUSTOM, 0x6E04, 0x06, nullptr, 0, 38},
    {"sound_jbl", "TREBLE_UP", true, P_CUSTOM, 0x6E04, 0x07, nullptr, 0, 38},
    {"sound_jbl", "TREBLE_DOWN", true, P_CUSTOM, 0x6E04, 0x08, nullptr, 0, 38},
    {"sound_jbl", "SOURCE", true, P_CUSTOM, 0x6E04, 0x09, nullptr, 0, 38},
    {"sound_jbl", "HDMI", true, P_CUSTOM, 0x6E04, 0x0A, nullptr, 0, 38},
    {"sound_jbl", "OPTICAL", true, P_CUSTOM, 0x6E04, 0x0B, nullptr, 0, 38},
    {"sound_jbl", "BT_INPUT", true, P_CUSTOM, 0x6E04, 0x0C, nullptr, 0, 38},
    {"sound_jbl", "MOVIE", true, P_CUSTOM, 0x6E04, 0x0D, nullptr, 0, 38},
    {"sound_jbl", "MUSIC", true, P_CUSTOM, 0x6E04, 0x0E, nullptr, 0, 38},
    {"sound_jbl", "PLAY_PAUSE", true, P_CUSTOM, 0x6E04, 0x0F, nullptr, 0, 38},
    {"sound_jbl", "PREV", true, P_NEC, 0xBD02, 0x0025, nullptr, 0, 38},
    {"sound_jbl", "NEXT", true, P_NEC, 0xBD02, 0x0027, nullptr, 0, 38},

    // SOUND | sound_hitachi
    {"sound_hitachi", "POWER", true, P_NEC, 0x005B, 0x0080, nullptr, 0, 38},
    {"sound_hitachi", "VOL_UP", true, P_NEC, 0x005B, 0x0082, nullptr, 0, 38},
    {"sound_hitachi", "MUTE", true, P_NEC, 0x005B, 0x0088, nullptr, 0, 38},
    {"sound_hitachi", "VOL_DOWN", true, P_NEC, 0x005B, 0x0083, nullptr, 0, 38},
    {"sound_hitachi", "BASS_UP", true, P_CUSTOM, 0x6E05, 0x05, nullptr, 0, 38},
    {"sound_hitachi", "BASS_DOWN", true, P_CUSTOM, 0x6E05, 0x06, nullptr, 0, 38},
    {"sound_hitachi", "TREBLE_UP", true, P_CUSTOM, 0x6E05, 0x07, nullptr, 0, 38},
    {"sound_hitachi", "TREBLE_DOWN", true, P_CUSTOM, 0x6E05, 0x08, nullptr, 0, 38},
    {"sound_hitachi", "SOURCE", true, P_CUSTOM, 0x6E05, 0x09, nullptr, 0, 38},
    {"sound_hitachi", "HDMI", true, P_CUSTOM, 0x6E05, 0x0A, nullptr, 0, 38},
    {"sound_hitachi", "OPTICAL", true, P_CUSTOM, 0x6E05, 0x0B, nullptr, 0, 38},
    {"sound_hitachi", "BT_INPUT", true, P_CUSTOM, 0x6E05, 0x0C, nullptr, 0, 38},
    {"sound_hitachi", "MOVIE", true, P_CUSTOM, 0x6E05, 0x0D, nullptr, 0, 38},
    {"sound_hitachi", "MUSIC", true, P_CUSTOM, 0x6E05, 0x0E, nullptr, 0, 38},
    {"sound_hitachi", "PLAY_PAUSE", true, P_CUSTOM, 0x6E05, 0x0F, nullptr, 0, 38},
    {"sound_hitachi", "PREV", true, P_CUSTOM, 0x6E05, 0x10, nullptr, 0, 38},
    {"sound_hitachi", "NEXT", true, P_CUSTOM, 0x6E05, 0x11, nullptr, 0, 38},

    // SOUND | sound_jvc
    {"sound_jvc", "POWER", true, P_NEC, 0x0001, 0x0000, nullptr, 0, 38},
    {"sound_jvc", "VOL_UP", true, P_NEC, 0x0001, 0x0009, nullptr, 0, 38},
    {"sound_jvc", "MUTE", true, P_NEC, 0x0001, 0x0008, nullptr, 0, 38},
    {"sound_jvc", "VOL_DOWN", true, P_NEC, 0x0001, 0x0001, nullptr, 0, 38},
    {"sound_jvc", "BASS_UP", true, P_CUSTOM, 0x6E06, 0x05, nullptr, 0, 38},
    {"sound_jvc", "BASS_DOWN", true, P_CUSTOM, 0x6E06, 0x06, nullptr, 0, 38},
    {"sound_jvc", "TREBLE_UP", true, P_CUSTOM, 0x6E06, 0x07, nullptr, 0, 38},
    {"sound_jvc", "TREBLE_DOWN", true, P_CUSTOM, 0x6E06, 0x08, nullptr, 0, 38},
    {"sound_jvc", "SOURCE", true, P_CUSTOM, 0x6E06, 0x09, nullptr, 0, 38},
    {"sound_jvc", "HDMI", true, P_CUSTOM, 0x6E06, 0x0A, nullptr, 0, 38},
    {"sound_jvc", "OPTICAL", true, P_CUSTOM, 0x6E06, 0x0B, nullptr, 0, 38},
    {"sound_jvc", "BT_INPUT", true, P_CUSTOM, 0x6E06, 0x0C, nullptr, 0, 38},
    {"sound_jvc", "MOVIE", true, P_CUSTOM, 0x6E06, 0x0D, nullptr, 0, 38},
    {"sound_jvc", "MUSIC", true, P_CUSTOM, 0x6E06, 0x0E, nullptr, 0, 38},
    {"sound_jvc", "PLAY_PAUSE", true, P_CUSTOM, 0x6E06, 0x0F, nullptr, 0, 38},
    {"sound_jvc", "PREV", true, P_CUSTOM, 0x6E06, 0x10, nullptr, 0, 38},
    {"sound_jvc", "NEXT", true, P_CUSTOM, 0x6E06, 0x11, nullptr, 0, 38},

    // SOUND | sound_klipsch
    {"sound_klipsch", "POWER", true, P_NEC, 0x0080, 0x001E, nullptr, 0, 38},
    {"sound_klipsch", "VOL_UP", true, P_NEC, 0x0080, 0x0003, nullptr, 0, 38},
    {"sound_klipsch", "MUTE", true, P_NEC, 0x0080, 0x0001, nullptr, 0, 38},
    {"sound_klipsch", "VOL_DOWN", true, P_NEC, 0x0080, 0x0006, nullptr, 0, 38},
    {"sound_klipsch", "BASS_UP", true, P_CUSTOM, 0x6E07, 0x05, nullptr, 0, 38},
    {"sound_klipsch", "BASS_DOWN", true, P_CUSTOM, 0x6E07, 0x06, nullptr, 0, 38},
    {"sound_klipsch", "TREBLE_UP", true, P_CUSTOM, 0x6E07, 0x07, nullptr, 0, 38},
    {"sound_klipsch", "TREBLE_DOWN", true, P_CUSTOM, 0x6E07, 0x08, nullptr, 0, 38},
    {"sound_klipsch", "SOURCE", true, P_CUSTOM, 0x6E07, 0x09, nullptr, 0, 38},
    {"sound_klipsch", "HDMI", true, P_CUSTOM, 0x6E07, 0x0A, nullptr, 0, 38},
    {"sound_klipsch", "OPTICAL", true, P_CUSTOM, 0x6E07, 0x0B, nullptr, 0, 38},
    {"sound_klipsch", "BT_INPUT", true, P_CUSTOM, 0x6E07, 0x0C, nullptr, 0, 38},
    {"sound_klipsch", "MOVIE", true, P_CUSTOM, 0x6E07, 0x0D, nullptr, 0, 38},
    {"sound_klipsch", "MUSIC", true, P_CUSTOM, 0x6E07, 0x0E, nullptr, 0, 38},
    {"sound_klipsch", "PLAY_PAUSE", true, P_CUSTOM, 0x6E07, 0x0F, nullptr, 0, 38},
    {"sound_klipsch", "PREV", true, P_CUSTOM, 0x6E07, 0x10, nullptr, 0, 38},
    {"sound_klipsch", "NEXT", true, P_CUSTOM, 0x6E07, 0x11, nullptr, 0, 38},

    // AC | ac_lg_6711
    {"ac_lg_6711", "POWER", true, P_LG_STATE, 0x0088, 0x0000, nullptr, 0, 38},
    {"ac_lg_6711", "COOL", true, P_LG_STATE, 0x0088, 0x0000, nullptr, 0, 38},
    {"ac_lg_6711", "HEAT", true, P_LG_STATE, 0x0088, 0x0004, nullptr, 0, 38},
    {"ac_lg_6711", "DRY", true, P_LG_STATE, 0x0088, 0x0001, nullptr, 0, 38},
    {"ac_lg_6711", "AUTO", true, P_LG_STATE, 0x0088, 0x0003, nullptr, 0, 38},
    {"ac_lg_6711", "FAN", true, P_LG_STATE, 0x0088, 0x0002, nullptr, 0, 38},
    {"ac_lg_6711", "SWING", true, P_LG_FIXED, 0x0088, 0x1000, nullptr, 0, 38},
    {"ac_lg_6711", "FAN_LOW", true, P_LG_STATE, 0x0088, 0x0001, nullptr, 0, 38},
    {"ac_lg_6711", "FAN_MED", true, P_LG_STATE, 0x0088, 0x0002, nullptr, 0, 38},
    {"ac_lg_6711", "FAN_HIGH", true, P_LG_STATE, 0x0088, 0x0004, nullptr, 0, 38},
    {"ac_lg_6711", "SLEEP", true, P_CUSTOM, 0x6E08, 0x0B, nullptr, 0, 38},
    {"ac_lg_6711", "TURBO", true, P_CUSTOM, 0x6E08, 0x0C, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_16", true, P_LG_STATE, 0x0088, 0x0010, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_17", true, P_LG_STATE, 0x0088, 0x0011, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_18", true, P_LG_STATE, 0x0088, 0x0012, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_19", true, P_LG_STATE, 0x0088, 0x0013, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_20", true, P_LG_STATE, 0x0088, 0x0014, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_21", true, P_LG_STATE, 0x0088, 0x0015, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_22", true, P_LG_STATE, 0x0088, 0x0016, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_23", true, P_LG_STATE, 0x0088, 0x0017, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_24", true, P_LG_STATE, 0x0088, 0x0018, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_25", true, P_LG_STATE, 0x0088, 0x0019, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_26", true, P_LG_STATE, 0x0088, 0x001A, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_27", true, P_LG_STATE, 0x0088, 0x001B, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_28", true, P_LG_STATE, 0x0088, 0x001C, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_29", true, P_LG_STATE, 0x0088, 0x001D, nullptr, 0, 38},
    {"ac_lg_6711", "TEMP_30", true, P_LG_STATE, 0x0088, 0x001E, nullptr, 0, 38},
    {"ac_lg_6711", "POWER_OFF", true, P_LG_STATE, 0x0088, 0xC005, nullptr, 0, 38},

    // TV | tv_samsung
    {"tv_samsung", "POWER", true, P_SAMSUNG, 0x0707, 0x02, nullptr, 0, 38},
    {"tv_samsung", "VOL_UP", true, P_SAMSUNG, 0x0707, 0x07, nullptr, 0, 38},
    {"tv_samsung", "MUTE", true, P_SAMSUNG, 0x0707, 0x0F, nullptr, 0, 38},
    {"tv_samsung", "CH_UP", true, P_SAMSUNG, 0x0707, 0x12, nullptr, 0, 38},
    {"tv_samsung", "VOL_DOWN", true, P_SAMSUNG, 0x0707, 0x0B, nullptr, 0, 38},
    {"tv_samsung", "MENU", true, P_SAMSUNG, 0x0707, 0x1A, nullptr, 0, 38},
    {"tv_samsung", "CH_DOWN", true, P_SAMSUNG, 0x0707, 0x10, nullptr, 0, 38},
    {"tv_samsung", "UP", true, P_SAMSUNG, 0x0707, 0x60, nullptr, 0, 38},
    {"tv_samsung", "LEFT", true, P_SAMSUNG, 0x0707, 0x65, nullptr, 0, 38},
    {"tv_samsung", "OK", true, P_SAMSUNG, 0x0707, 0x68, nullptr, 0, 38},
    {"tv_samsung", "RIGHT", true, P_SAMSUNG, 0x0707, 0x62, nullptr, 0, 38},
    {"tv_samsung", "DOWN", true, P_SAMSUNG, 0x0707, 0x61, nullptr, 0, 38},
    {"tv_samsung", "HOME", true, P_SAMSUNG, 0x0707, 0x79, nullptr, 0, 38},
    {"tv_samsung", "BACK", true, P_SAMSUNG, 0x0707, 0x58, nullptr, 0, 38},
    {"tv_samsung", "SOURCE", true, P_SAMSUNG, 0x0707, 0x01, nullptr, 0, 38},
    {"tv_samsung", "INFO", true, P_SAMSUNG, 0x0707, 0x1F, nullptr, 0, 38},
    {"tv_samsung", "EXIT", true, P_SAMSUNG, 0x0707, 0x2D, nullptr, 0, 38},
    {"tv_samsung", "NUM_0", true, P_SAMSUNG, 0x0707, 0x11, nullptr, 0, 38},
    {"tv_samsung", "NUM_1", true, P_SAMSUNG, 0x0707, 0x04, nullptr, 0, 38},
    {"tv_samsung", "NUM_2", true, P_SAMSUNG, 0x0707, 0x05, nullptr, 0, 38},
    {"tv_samsung", "NUM_3", true, P_SAMSUNG, 0x0707, 0x06, nullptr, 0, 38},
    {"tv_samsung", "NUM_4", true, P_SAMSUNG, 0x0707, 0x08, nullptr, 0, 38},
    {"tv_samsung", "NUM_5", true, P_SAMSUNG, 0x0707, 0x09, nullptr, 0, 38},
    {"tv_samsung", "NUM_6", true, P_SAMSUNG, 0x0707, 0x0A, nullptr, 0, 38},
    {"tv_samsung", "NUM_7", true, P_SAMSUNG, 0x0707, 0x0C, nullptr, 0, 38},
    {"tv_samsung", "NUM_8", true, P_SAMSUNG, 0x0707, 0x0D, nullptr, 0, 38},
    {"tv_samsung", "NUM_9", true, P_SAMSUNG, 0x0707, 0x0E, nullptr, 0, 38},

    // TV | tv_lg
    {"tv_lg", "POWER", true, P_NEC, 0x0004, 0x08, nullptr, 0, 38},
    {"tv_lg", "VOL_UP", true, P_NEC, 0x0004, 0x02, nullptr, 0, 38},
    {"tv_lg", "MUTE", true, P_NEC, 0x0004, 0x09, nullptr, 0, 38},
    {"tv_lg", "CH_UP", true, P_NEC, 0x0004, 0x00, nullptr, 0, 38},
    {"tv_lg", "VOL_DOWN", true, P_NEC, 0x0004, 0x03, nullptr, 0, 38},
    {"tv_lg", "MENU", true, P_NEC, 0x0004, 0x43, nullptr, 0, 38},
    {"tv_lg", "CH_DOWN", true, P_NEC, 0x0004, 0x01, nullptr, 0, 38},
    {"tv_lg", "UP", true, P_NEC, 0x0004, 0x40, nullptr, 0, 38},
    {"tv_lg", "LEFT", true, P_NEC, 0x0004, 0x07, nullptr, 0, 38},
    {"tv_lg", "OK", true, P_NEC, 0x0004, 0x44, nullptr, 0, 38},
    {"tv_lg", "RIGHT", true, P_NEC, 0x0004, 0x06, nullptr, 0, 38},
    {"tv_lg", "DOWN", true, P_NEC, 0x0004, 0x41, nullptr, 0, 38},
    {"tv_lg", "HOME", true, P_CUSTOM, 0x6D0A, 0x13, nullptr, 0, 38},
    {"tv_lg", "BACK", true, P_NEC, 0x0004, 0x28, nullptr, 0, 38},
    {"tv_lg", "SOURCE", true, P_NEC, 0x0004, 0x0B, nullptr, 0, 38},
    {"tv_lg", "INFO", true, P_NEC, 0x0004, 0xAA, nullptr, 0, 38},
    {"tv_lg", "EXIT", true, P_NEC, 0x0004, 0x5B, nullptr, 0, 38},
    {"tv_lg", "NUM_0", true, P_NEC, 0x0004, 0x10, nullptr, 0, 38},
    {"tv_lg", "NUM_1", true, P_NEC, 0x0004, 0x11, nullptr, 0, 38},
    {"tv_lg", "NUM_2", true, P_NEC, 0x0004, 0x12, nullptr, 0, 38},
    {"tv_lg", "NUM_3", true, P_NEC, 0x0004, 0x13, nullptr, 0, 38},
    {"tv_lg", "NUM_4", true, P_NEC, 0x0004, 0x14, nullptr, 0, 38},
    {"tv_lg", "NUM_5", true, P_NEC, 0x0004, 0x15, nullptr, 0, 38},
    {"tv_lg", "NUM_6", true, P_NEC, 0x0004, 0x16, nullptr, 0, 38},
    {"tv_lg", "NUM_7", true, P_NEC, 0x0004, 0x17, nullptr, 0, 38},
    {"tv_lg", "NUM_8", true, P_NEC, 0x0004, 0x18, nullptr, 0, 38},
    {"tv_lg", "NUM_9", true, P_NEC, 0x0004, 0x19, nullptr, 0, 38},

    // TV | tv_sony
    {"tv_sony", "POWER", true, P_SONY, 0x0001, 0x15, nullptr, 0, 38},
    {"tv_sony", "VOL_UP", true, P_SONY, 0x0001, 0x12, nullptr, 0, 38},
    {"tv_sony", "MUTE", true, P_SONY, 0x0001, 0x14, nullptr, 0, 38},
    {"tv_sony", "CH_UP", true, P_SONY, 0x0001, 0x10, nullptr, 0, 38},
    {"tv_sony", "VOL_DOWN", true, P_SONY, 0x0001, 0x13, nullptr, 0, 38},
    {"tv_sony", "MENU", true, P_SONY, 0x0001, 0x60, nullptr, 0, 38},
    {"tv_sony", "CH_DOWN", true, P_SONY, 0x0001, 0x11, nullptr, 0, 38},
    {"tv_sony", "UP", true, P_SONY, 0x0001, 0x74, nullptr, 0, 38},
    {"tv_sony", "LEFT", true, P_SONY, 0x0001, 0x34, nullptr, 0, 38},
    {"tv_sony", "OK", true, P_SONY, 0x0001, 0x65, nullptr, 0, 38},
    {"tv_sony", "RIGHT", true, P_SONY, 0x0001, 0x33, nullptr, 0, 38},
    {"tv_sony", "DOWN", true, P_SONY, 0x0001, 0x75, nullptr, 0, 38},
    {"tv_sony", "HOME", true, P_CUSTOM, 0x6D0B, 0x13, nullptr, 0, 38},
    {"tv_sony", "BACK", true, P_CUSTOM, 0x6D0B, 0x02, nullptr, 0, 38},
    {"tv_sony", "SOURCE", true, P_SONY, 0x0001, 0x25, nullptr, 0, 38},
    {"tv_sony", "INFO", true, P_SONY, 0x0001, 0x3A, nullptr, 0, 38},
    {"tv_sony", "EXIT", true, P_SONY, 0x0001, 0x63, nullptr, 0, 38},
    {"tv_sony", "NUM_0", true, P_SONY, 0x0001, 0x09, nullptr, 0, 38},
    {"tv_sony", "NUM_1", true, P_SONY, 0x0001, 0x00, nullptr, 0, 38},
    {"tv_sony", "NUM_2", true, P_SONY, 0x0001, 0x01, nullptr, 0, 38},
    {"tv_sony", "NUM_3", true, P_SONY, 0x0001, 0x02, nullptr, 0, 38},
    {"tv_sony", "NUM_4", true, P_SONY, 0x0001, 0x03, nullptr, 0, 38},
    {"tv_sony", "NUM_5", true, P_SONY, 0x0001, 0x04, nullptr, 0, 38},
    {"tv_sony", "NUM_6", true, P_SONY, 0x0001, 0x05, nullptr, 0, 38},
    {"tv_sony", "NUM_7", true, P_SONY, 0x0001, 0x06, nullptr, 0, 38},
    {"tv_sony", "NUM_8", true, P_SONY, 0x0001, 0x07, nullptr, 0, 38},
    {"tv_sony", "NUM_9", true, P_SONY, 0x0001, 0x08, nullptr, 0, 38},

    // TV | tv_samsung_custom
    {"tv_samsung_custom", "POWER", true, P_CUSTOM, 0x6D0C, 0x28, nullptr, 0, 38},
    {"tv_samsung_custom", "VOL_UP", true, P_CUSTOM, 0x6D0C, 0x4C, nullptr, 0, 38},
    {"tv_samsung_custom", "MUTE", true, P_CUSTOM, 0x6D0C, 0x19, nullptr, 0, 38},
    {"tv_samsung_custom", "CH_UP", true, P_CUSTOM, 0x6D0C, 0x08, nullptr, 0, 38},
    {"tv_samsung_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D0C, 0x4B, nullptr, 0, 38},
    {"tv_samsung_custom", "MENU", true, P_CUSTOM, 0x6D0C, 0x16, nullptr, 0, 38},
    {"tv_samsung_custom", "CH_DOWN", true, P_CUSTOM, 0x6D0C, 0x07, nullptr, 0, 38},
    {"tv_samsung_custom", "UP", true, P_CUSTOM, 0x6D0C, 0x4A, nullptr, 0, 38},
    {"tv_samsung_custom", "LEFT", true, P_CUSTOM, 0x6D0C, 0x15, nullptr, 0, 38},
    {"tv_samsung_custom", "OK", true, P_CUSTOM, 0x6D0C, 0x25, nullptr, 0, 38},
    {"tv_samsung_custom", "RIGHT", true, P_CUSTOM, 0x6D0C, 0x2B, nullptr, 0, 38},
    {"tv_samsung_custom", "DOWN", true, P_CUSTOM, 0x6D0C, 0x0A, nullptr, 0, 38},
    {"tv_samsung_custom", "HOME", true, P_CUSTOM, 0x6D0C, 0x13, nullptr, 0, 38},
    {"tv_samsung_custom", "BACK", true, P_CUSTOM, 0x6D0C, 0x02, nullptr, 0, 38},
    {"tv_samsung_custom", "SOURCE", true, P_CUSTOM, 0x6D0C, 0x2D, nullptr, 0, 38},
    {"tv_samsung_custom", "INFO", true, P_CUSTOM, 0x6D0C, 0x14, nullptr, 0, 38},
    {"tv_samsung_custom", "EXIT", true, P_CUSTOM, 0x6D0C, 0x0C, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_0", true, P_CUSTOM, 0x6D0C, 0x1B, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_1", true, P_CUSTOM, 0x6D0C, 0x1C, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_2", true, P_CUSTOM, 0x6D0C, 0x1D, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_3", true, P_CUSTOM, 0x6D0C, 0x1E, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_4", true, P_CUSTOM, 0x6D0C, 0x1F, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_5", true, P_CUSTOM, 0x6D0C, 0x20, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_6", true, P_CUSTOM, 0x6D0C, 0x21, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_7", true, P_CUSTOM, 0x6D0C, 0x22, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_8", true, P_CUSTOM, 0x6D0C, 0x23, nullptr, 0, 38},
    {"tv_samsung_custom", "NUM_9", true, P_CUSTOM, 0x6D0C, 0x24, nullptr, 0, 38},

    // TV | tv_lg_custom
    {"tv_lg_custom", "POWER", true, P_CUSTOM, 0x6D0D, 0x28, nullptr, 0, 38},
    {"tv_lg_custom", "VOL_UP", true, P_CUSTOM, 0x6D0D, 0x4C, nullptr, 0, 38},
    {"tv_lg_custom", "MUTE", true, P_CUSTOM, 0x6D0D, 0x19, nullptr, 0, 38},
    {"tv_lg_custom", "CH_UP", true, P_CUSTOM, 0x6D0D, 0x08, nullptr, 0, 38},
    {"tv_lg_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D0D, 0x4B, nullptr, 0, 38},
    {"tv_lg_custom", "MENU", true, P_CUSTOM, 0x6D0D, 0x16, nullptr, 0, 38},
    {"tv_lg_custom", "CH_DOWN", true, P_CUSTOM, 0x6D0D, 0x07, nullptr, 0, 38},
    {"tv_lg_custom", "UP", true, P_CUSTOM, 0x6D0D, 0x4A, nullptr, 0, 38},
    {"tv_lg_custom", "LEFT", true, P_CUSTOM, 0x6D0D, 0x15, nullptr, 0, 38},
    {"tv_lg_custom", "OK", true, P_CUSTOM, 0x6D0D, 0x25, nullptr, 0, 38},
    {"tv_lg_custom", "RIGHT", true, P_CUSTOM, 0x6D0D, 0x2B, nullptr, 0, 38},
    {"tv_lg_custom", "DOWN", true, P_CUSTOM, 0x6D0D, 0x0A, nullptr, 0, 38},
    {"tv_lg_custom", "HOME", true, P_CUSTOM, 0x6D0D, 0x13, nullptr, 0, 38},
    {"tv_lg_custom", "BACK", true, P_CUSTOM, 0x6D0D, 0x02, nullptr, 0, 38},
    {"tv_lg_custom", "SOURCE", true, P_CUSTOM, 0x6D0D, 0x2D, nullptr, 0, 38},
    {"tv_lg_custom", "INFO", true, P_CUSTOM, 0x6D0D, 0x14, nullptr, 0, 38},
    {"tv_lg_custom", "EXIT", true, P_CUSTOM, 0x6D0D, 0x0C, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_0", true, P_CUSTOM, 0x6D0D, 0x1B, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_1", true, P_CUSTOM, 0x6D0D, 0x1C, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_2", true, P_CUSTOM, 0x6D0D, 0x1D, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_3", true, P_CUSTOM, 0x6D0D, 0x1E, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_4", true, P_CUSTOM, 0x6D0D, 0x1F, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_5", true, P_CUSTOM, 0x6D0D, 0x20, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_6", true, P_CUSTOM, 0x6D0D, 0x21, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_7", true, P_CUSTOM, 0x6D0D, 0x22, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_8", true, P_CUSTOM, 0x6D0D, 0x23, nullptr, 0, 38},
    {"tv_lg_custom", "NUM_9", true, P_CUSTOM, 0x6D0D, 0x24, nullptr, 0, 38},

    // TV | tv_sony_custom
    {"tv_sony_custom", "POWER", true, P_CUSTOM, 0x6D0E, 0x28, nullptr, 0, 38},
    {"tv_sony_custom", "VOL_UP", true, P_CUSTOM, 0x6D0E, 0x4C, nullptr, 0, 38},
    {"tv_sony_custom", "MUTE", true, P_CUSTOM, 0x6D0E, 0x19, nullptr, 0, 38},
    {"tv_sony_custom", "CH_UP", true, P_CUSTOM, 0x6D0E, 0x08, nullptr, 0, 38},
    {"tv_sony_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D0E, 0x4B, nullptr, 0, 38},
    {"tv_sony_custom", "MENU", true, P_CUSTOM, 0x6D0E, 0x16, nullptr, 0, 38},
    {"tv_sony_custom", "CH_DOWN", true, P_CUSTOM, 0x6D0E, 0x07, nullptr, 0, 38},
    {"tv_sony_custom", "UP", true, P_CUSTOM, 0x6D0E, 0x4A, nullptr, 0, 38},
    {"tv_sony_custom", "LEFT", true, P_CUSTOM, 0x6D0E, 0x15, nullptr, 0, 38},
    {"tv_sony_custom", "OK", true, P_CUSTOM, 0x6D0E, 0x25, nullptr, 0, 38},
    {"tv_sony_custom", "RIGHT", true, P_CUSTOM, 0x6D0E, 0x2B, nullptr, 0, 38},
    {"tv_sony_custom", "DOWN", true, P_CUSTOM, 0x6D0E, 0x0A, nullptr, 0, 38},
    {"tv_sony_custom", "HOME", true, P_CUSTOM, 0x6D0E, 0x13, nullptr, 0, 38},
    {"tv_sony_custom", "BACK", true, P_CUSTOM, 0x6D0E, 0x02, nullptr, 0, 38},
    {"tv_sony_custom", "SOURCE", true, P_CUSTOM, 0x6D0E, 0x2D, nullptr, 0, 38},
    {"tv_sony_custom", "INFO", true, P_CUSTOM, 0x6D0E, 0x14, nullptr, 0, 38},
    {"tv_sony_custom", "EXIT", true, P_CUSTOM, 0x6D0E, 0x0C, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_0", true, P_CUSTOM, 0x6D0E, 0x1B, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_1", true, P_CUSTOM, 0x6D0E, 0x1C, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_2", true, P_CUSTOM, 0x6D0E, 0x1D, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_3", true, P_CUSTOM, 0x6D0E, 0x1E, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_4", true, P_CUSTOM, 0x6D0E, 0x1F, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_5", true, P_CUSTOM, 0x6D0E, 0x20, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_6", true, P_CUSTOM, 0x6D0E, 0x21, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_7", true, P_CUSTOM, 0x6D0E, 0x22, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_8", true, P_CUSTOM, 0x6D0E, 0x23, nullptr, 0, 38},
    {"tv_sony_custom", "NUM_9", true, P_CUSTOM, 0x6D0E, 0x24, nullptr, 0, 38},

    // TV | tv_panasonic_custom
    {"tv_panasonic_custom", "POWER", true, P_CUSTOM, 0x6D0F, 0x28, nullptr, 0, 38},
    {"tv_panasonic_custom", "VOL_UP", true, P_CUSTOM, 0x6D0F, 0x4C, nullptr, 0, 38},
    {"tv_panasonic_custom", "MUTE", true, P_CUSTOM, 0x6D0F, 0x19, nullptr, 0, 38},
    {"tv_panasonic_custom", "CH_UP", true, P_CUSTOM, 0x6D0F, 0x08, nullptr, 0, 38},
    {"tv_panasonic_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D0F, 0x4B, nullptr, 0, 38},
    {"tv_panasonic_custom", "MENU", true, P_CUSTOM, 0x6D0F, 0x16, nullptr, 0, 38},
    {"tv_panasonic_custom", "CH_DOWN", true, P_CUSTOM, 0x6D0F, 0x07, nullptr, 0, 38},
    {"tv_panasonic_custom", "UP", true, P_CUSTOM, 0x6D0F, 0x4A, nullptr, 0, 38},
    {"tv_panasonic_custom", "LEFT", true, P_CUSTOM, 0x6D0F, 0x15, nullptr, 0, 38},
    {"tv_panasonic_custom", "OK", true, P_CUSTOM, 0x6D0F, 0x25, nullptr, 0, 38},
    {"tv_panasonic_custom", "RIGHT", true, P_CUSTOM, 0x6D0F, 0x2B, nullptr, 0, 38},
    {"tv_panasonic_custom", "DOWN", true, P_CUSTOM, 0x6D0F, 0x0A, nullptr, 0, 38},
    {"tv_panasonic_custom", "HOME", true, P_CUSTOM, 0x6D0F, 0x13, nullptr, 0, 38},
    {"tv_panasonic_custom", "BACK", true, P_CUSTOM, 0x6D0F, 0x02, nullptr, 0, 38},
    {"tv_panasonic_custom", "SOURCE", true, P_CUSTOM, 0x6D0F, 0x2D, nullptr, 0, 38},
    {"tv_panasonic_custom", "INFO", true, P_CUSTOM, 0x6D0F, 0x14, nullptr, 0, 38},
    {"tv_panasonic_custom", "EXIT", true, P_CUSTOM, 0x6D0F, 0x0C, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_0", true, P_CUSTOM, 0x6D0F, 0x1B, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_1", true, P_CUSTOM, 0x6D0F, 0x1C, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_2", true, P_CUSTOM, 0x6D0F, 0x1D, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_3", true, P_CUSTOM, 0x6D0F, 0x1E, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_4", true, P_CUSTOM, 0x6D0F, 0x1F, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_5", true, P_CUSTOM, 0x6D0F, 0x20, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_6", true, P_CUSTOM, 0x6D0F, 0x21, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_7", true, P_CUSTOM, 0x6D0F, 0x22, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_8", true, P_CUSTOM, 0x6D0F, 0x23, nullptr, 0, 38},
    {"tv_panasonic_custom", "NUM_9", true, P_CUSTOM, 0x6D0F, 0x24, nullptr, 0, 38},

    // TV | tv_tcl_custom
    {"tv_tcl_custom", "POWER", true, P_CUSTOM, 0x6D10, 0x28, nullptr, 0, 38},
    {"tv_tcl_custom", "VOL_UP", true, P_CUSTOM, 0x6D10, 0x4C, nullptr, 0, 38},
    {"tv_tcl_custom", "MUTE", true, P_CUSTOM, 0x6D10, 0x19, nullptr, 0, 38},
    {"tv_tcl_custom", "CH_UP", true, P_CUSTOM, 0x6D10, 0x08, nullptr, 0, 38},
    {"tv_tcl_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D10, 0x4B, nullptr, 0, 38},
    {"tv_tcl_custom", "MENU", true, P_CUSTOM, 0x6D10, 0x16, nullptr, 0, 38},
    {"tv_tcl_custom", "CH_DOWN", true, P_CUSTOM, 0x6D10, 0x07, nullptr, 0, 38},
    {"tv_tcl_custom", "UP", true, P_CUSTOM, 0x6D10, 0x4A, nullptr, 0, 38},
    {"tv_tcl_custom", "LEFT", true, P_CUSTOM, 0x6D10, 0x15, nullptr, 0, 38},
    {"tv_tcl_custom", "OK", true, P_CUSTOM, 0x6D10, 0x25, nullptr, 0, 38},
    {"tv_tcl_custom", "RIGHT", true, P_CUSTOM, 0x6D10, 0x2B, nullptr, 0, 38},
    {"tv_tcl_custom", "DOWN", true, P_CUSTOM, 0x6D10, 0x0A, nullptr, 0, 38},
    {"tv_tcl_custom", "HOME", true, P_CUSTOM, 0x6D10, 0x13, nullptr, 0, 38},
    {"tv_tcl_custom", "BACK", true, P_CUSTOM, 0x6D10, 0x02, nullptr, 0, 38},
    {"tv_tcl_custom", "SOURCE", true, P_CUSTOM, 0x6D10, 0x2D, nullptr, 0, 38},
    {"tv_tcl_custom", "INFO", true, P_CUSTOM, 0x6D10, 0x14, nullptr, 0, 38},
    {"tv_tcl_custom", "EXIT", true, P_CUSTOM, 0x6D10, 0x0C, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_0", true, P_CUSTOM, 0x6D10, 0x1B, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_1", true, P_CUSTOM, 0x6D10, 0x1C, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_2", true, P_CUSTOM, 0x6D10, 0x1D, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_3", true, P_CUSTOM, 0x6D10, 0x1E, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_4", true, P_CUSTOM, 0x6D10, 0x1F, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_5", true, P_CUSTOM, 0x6D10, 0x20, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_6", true, P_CUSTOM, 0x6D10, 0x21, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_7", true, P_CUSTOM, 0x6D10, 0x22, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_8", true, P_CUSTOM, 0x6D10, 0x23, nullptr, 0, 38},
    {"tv_tcl_custom", "NUM_9", true, P_CUSTOM, 0x6D10, 0x24, nullptr, 0, 38},

    // TV | tv_mixiaomi_custom
    {"tv_mixiaomi_custom", "POWER", true, P_CUSTOM, 0x6D11, 0x28, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "VOL_UP", true, P_CUSTOM, 0x6D11, 0x4C, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "MUTE", true, P_CUSTOM, 0x6D11, 0x19, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "CH_UP", true, P_CUSTOM, 0x6D11, 0x08, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D11, 0x4B, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "MENU", true, P_CUSTOM, 0x6D11, 0x16, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "CH_DOWN", true, P_CUSTOM, 0x6D11, 0x07, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "UP", true, P_CUSTOM, 0x6D11, 0x4A, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "LEFT", true, P_CUSTOM, 0x6D11, 0x15, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "OK", true, P_CUSTOM, 0x6D11, 0x25, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "RIGHT", true, P_CUSTOM, 0x6D11, 0x2B, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "DOWN", true, P_CUSTOM, 0x6D11, 0x0A, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "HOME", true, P_CUSTOM, 0x6D11, 0x13, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "BACK", true, P_CUSTOM, 0x6D11, 0x02, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "SOURCE", true, P_CUSTOM, 0x6D11, 0x2D, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "INFO", true, P_CUSTOM, 0x6D11, 0x14, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "EXIT", true, P_CUSTOM, 0x6D11, 0x0C, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_0", true, P_CUSTOM, 0x6D11, 0x1B, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_1", true, P_CUSTOM, 0x6D11, 0x1C, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_2", true, P_CUSTOM, 0x6D11, 0x1D, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_3", true, P_CUSTOM, 0x6D11, 0x1E, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_4", true, P_CUSTOM, 0x6D11, 0x1F, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_5", true, P_CUSTOM, 0x6D11, 0x20, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_6", true, P_CUSTOM, 0x6D11, 0x21, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_7", true, P_CUSTOM, 0x6D11, 0x22, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_8", true, P_CUSTOM, 0x6D11, 0x23, nullptr, 0, 38},
    {"tv_mixiaomi_custom", "NUM_9", true, P_CUSTOM, 0x6D11, 0x24, nullptr, 0, 38},

    // TV | tv_oneplus_custom
    {"tv_oneplus_custom", "POWER", true, P_CUSTOM, 0x6D12, 0x28, nullptr, 0, 38},
    {"tv_oneplus_custom", "VOL_UP", true, P_CUSTOM, 0x6D12, 0x4C, nullptr, 0, 38},
    {"tv_oneplus_custom", "MUTE", true, P_CUSTOM, 0x6D12, 0x19, nullptr, 0, 38},
    {"tv_oneplus_custom", "CH_UP", true, P_CUSTOM, 0x6D12, 0x08, nullptr, 0, 38},
    {"tv_oneplus_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D12, 0x4B, nullptr, 0, 38},
    {"tv_oneplus_custom", "MENU", true, P_CUSTOM, 0x6D12, 0x16, nullptr, 0, 38},
    {"tv_oneplus_custom", "CH_DOWN", true, P_CUSTOM, 0x6D12, 0x07, nullptr, 0, 38},
    {"tv_oneplus_custom", "UP", true, P_CUSTOM, 0x6D12, 0x4A, nullptr, 0, 38},
    {"tv_oneplus_custom", "LEFT", true, P_CUSTOM, 0x6D12, 0x15, nullptr, 0, 38},
    {"tv_oneplus_custom", "OK", true, P_CUSTOM, 0x6D12, 0x25, nullptr, 0, 38},
    {"tv_oneplus_custom", "RIGHT", true, P_CUSTOM, 0x6D12, 0x2B, nullptr, 0, 38},
    {"tv_oneplus_custom", "DOWN", true, P_CUSTOM, 0x6D12, 0x0A, nullptr, 0, 38},
    {"tv_oneplus_custom", "HOME", true, P_CUSTOM, 0x6D12, 0x13, nullptr, 0, 38},
    {"tv_oneplus_custom", "BACK", true, P_CUSTOM, 0x6D12, 0x02, nullptr, 0, 38},
    {"tv_oneplus_custom", "SOURCE", true, P_CUSTOM, 0x6D12, 0x2D, nullptr, 0, 38},
    {"tv_oneplus_custom", "INFO", true, P_CUSTOM, 0x6D12, 0x14, nullptr, 0, 38},
    {"tv_oneplus_custom", "EXIT", true, P_CUSTOM, 0x6D12, 0x0C, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_0", true, P_CUSTOM, 0x6D12, 0x1B, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_1", true, P_CUSTOM, 0x6D12, 0x1C, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_2", true, P_CUSTOM, 0x6D12, 0x1D, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_3", true, P_CUSTOM, 0x6D12, 0x1E, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_4", true, P_CUSTOM, 0x6D12, 0x1F, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_5", true, P_CUSTOM, 0x6D12, 0x20, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_6", true, P_CUSTOM, 0x6D12, 0x21, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_7", true, P_CUSTOM, 0x6D12, 0x22, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_8", true, P_CUSTOM, 0x6D12, 0x23, nullptr, 0, 38},
    {"tv_oneplus_custom", "NUM_9", true, P_CUSTOM, 0x6D12, 0x24, nullptr, 0, 38},

    // TV | tv_hisense_custom
    {"tv_hisense_custom", "POWER", true, P_CUSTOM, 0x6D13, 0x28, nullptr, 0, 38},
    {"tv_hisense_custom", "VOL_UP", true, P_CUSTOM, 0x6D13, 0x4C, nullptr, 0, 38},
    {"tv_hisense_custom", "MUTE", true, P_CUSTOM, 0x6D13, 0x19, nullptr, 0, 38},
    {"tv_hisense_custom", "CH_UP", true, P_CUSTOM, 0x6D13, 0x08, nullptr, 0, 38},
    {"tv_hisense_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D13, 0x4B, nullptr, 0, 38},
    {"tv_hisense_custom", "MENU", true, P_CUSTOM, 0x6D13, 0x16, nullptr, 0, 38},
    {"tv_hisense_custom", "CH_DOWN", true, P_CUSTOM, 0x6D13, 0x07, nullptr, 0, 38},
    {"tv_hisense_custom", "UP", true, P_CUSTOM, 0x6D13, 0x4A, nullptr, 0, 38},
    {"tv_hisense_custom", "LEFT", true, P_CUSTOM, 0x6D13, 0x15, nullptr, 0, 38},
    {"tv_hisense_custom", "OK", true, P_CUSTOM, 0x6D13, 0x25, nullptr, 0, 38},
    {"tv_hisense_custom", "RIGHT", true, P_CUSTOM, 0x6D13, 0x2B, nullptr, 0, 38},
    {"tv_hisense_custom", "DOWN", true, P_CUSTOM, 0x6D13, 0x0A, nullptr, 0, 38},
    {"tv_hisense_custom", "HOME", true, P_CUSTOM, 0x6D13, 0x13, nullptr, 0, 38},
    {"tv_hisense_custom", "BACK", true, P_CUSTOM, 0x6D13, 0x02, nullptr, 0, 38},
    {"tv_hisense_custom", "SOURCE", true, P_CUSTOM, 0x6D13, 0x2D, nullptr, 0, 38},
    {"tv_hisense_custom", "INFO", true, P_CUSTOM, 0x6D13, 0x14, nullptr, 0, 38},
    {"tv_hisense_custom", "EXIT", true, P_CUSTOM, 0x6D13, 0x0C, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_0", true, P_CUSTOM, 0x6D13, 0x1B, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_1", true, P_CUSTOM, 0x6D13, 0x1C, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_2", true, P_CUSTOM, 0x6D13, 0x1D, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_3", true, P_CUSTOM, 0x6D13, 0x1E, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_4", true, P_CUSTOM, 0x6D13, 0x1F, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_5", true, P_CUSTOM, 0x6D13, 0x20, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_6", true, P_CUSTOM, 0x6D13, 0x21, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_7", true, P_CUSTOM, 0x6D13, 0x22, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_8", true, P_CUSTOM, 0x6D13, 0x23, nullptr, 0, 38},
    {"tv_hisense_custom", "NUM_9", true, P_CUSTOM, 0x6D13, 0x24, nullptr, 0, 38},

    // TV | tv_other_custom
    {"tv_other_custom", "POWER", true, P_CUSTOM, 0x6D14, 0x28, nullptr, 0, 38},
    {"tv_other_custom", "VOL_UP", true, P_CUSTOM, 0x6D14, 0x4C, nullptr, 0, 38},
    {"tv_other_custom", "MUTE", true, P_CUSTOM, 0x6D14, 0x19, nullptr, 0, 38},
    {"tv_other_custom", "CH_UP", true, P_CUSTOM, 0x6D14, 0x08, nullptr, 0, 38},
    {"tv_other_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D14, 0x4B, nullptr, 0, 38},
    {"tv_other_custom", "MENU", true, P_CUSTOM, 0x6D14, 0x16, nullptr, 0, 38},
    {"tv_other_custom", "CH_DOWN", true, P_CUSTOM, 0x6D14, 0x07, nullptr, 0, 38},
    {"tv_other_custom", "UP", true, P_CUSTOM, 0x6D14, 0x4A, nullptr, 0, 38},
    {"tv_other_custom", "LEFT", true, P_CUSTOM, 0x6D14, 0x15, nullptr, 0, 38},
    {"tv_other_custom", "OK", true, P_CUSTOM, 0x6D14, 0x25, nullptr, 0, 38},
    {"tv_other_custom", "RIGHT", true, P_CUSTOM, 0x6D14, 0x2B, nullptr, 0, 38},
    {"tv_other_custom", "DOWN", true, P_CUSTOM, 0x6D14, 0x0A, nullptr, 0, 38},
    {"tv_other_custom", "HOME", true, P_CUSTOM, 0x6D14, 0x13, nullptr, 0, 38},
    {"tv_other_custom", "BACK", true, P_CUSTOM, 0x6D14, 0x02, nullptr, 0, 38},
    {"tv_other_custom", "SOURCE", true, P_CUSTOM, 0x6D14, 0x2D, nullptr, 0, 38},
    {"tv_other_custom", "INFO", true, P_CUSTOM, 0x6D14, 0x14, nullptr, 0, 38},
    {"tv_other_custom", "EXIT", true, P_CUSTOM, 0x6D14, 0x0C, nullptr, 0, 38},
    {"tv_other_custom", "NUM_0", true, P_CUSTOM, 0x6D14, 0x1B, nullptr, 0, 38},
    {"tv_other_custom", "NUM_1", true, P_CUSTOM, 0x6D14, 0x1C, nullptr, 0, 38},
    {"tv_other_custom", "NUM_2", true, P_CUSTOM, 0x6D14, 0x1D, nullptr, 0, 38},
    {"tv_other_custom", "NUM_3", true, P_CUSTOM, 0x6D14, 0x1E, nullptr, 0, 38},
    {"tv_other_custom", "NUM_4", true, P_CUSTOM, 0x6D14, 0x1F, nullptr, 0, 38},
    {"tv_other_custom", "NUM_5", true, P_CUSTOM, 0x6D14, 0x20, nullptr, 0, 38},
    {"tv_other_custom", "NUM_6", true, P_CUSTOM, 0x6D14, 0x21, nullptr, 0, 38},
    {"tv_other_custom", "NUM_7", true, P_CUSTOM, 0x6D14, 0x22, nullptr, 0, 38},
    {"tv_other_custom", "NUM_8", true, P_CUSTOM, 0x6D14, 0x23, nullptr, 0, 38},
    {"tv_other_custom", "NUM_9", true, P_CUSTOM, 0x6D14, 0x24, nullptr, 0, 38},

    // AC | ac_daikin
    {"ac_daikin", "POWER", true, P_CUSTOM, 0x6D15, 0x28, nullptr, 0, 38},
    {"ac_daikin", "COOL", true, P_CUSTOM, 0x6D15, 0x09, nullptr, 0, 38},
    {"ac_daikin", "HEAT", true, P_CUSTOM, 0x6D15, 0x12, nullptr, 0, 38},
    {"ac_daikin", "DRY", true, P_CUSTOM, 0x6D15, 0x0B, nullptr, 0, 38},
    {"ac_daikin", "AUTO", true, P_CUSTOM, 0x6D15, 0x01, nullptr, 0, 38},
    {"ac_daikin", "FAN", true, P_CUSTOM, 0x6D15, 0x0D, nullptr, 0, 38},
    {"ac_daikin", "SWING", true, P_CUSTOM, 0x6D15, 0x36, nullptr, 0, 38},
    {"ac_daikin", "FAN_LOW", true, P_CUSTOM, 0x6D15, 0x0F, nullptr, 0, 38},
    {"ac_daikin", "FAN_MED", true, P_CUSTOM, 0x6D15, 0x10, nullptr, 0, 38},
    {"ac_daikin", "FAN_HIGH", true, P_CUSTOM, 0x6D15, 0x0E, nullptr, 0, 38},
    {"ac_daikin", "SLEEP", true, P_CUSTOM, 0x6D15, 0x2C, nullptr, 0, 38},
    {"ac_daikin", "TURBO", true, P_CUSTOM, 0x6D15, 0x49, nullptr, 0, 38},
    {"ac_daikin", "TEMP_16", true, P_CUSTOM, 0x6D15, 0x37, nullptr, 0, 38},
    {"ac_daikin", "TEMP_17", true, P_CUSTOM, 0x6D15, 0x38, nullptr, 0, 38},
    {"ac_daikin", "TEMP_18", true, P_CUSTOM, 0x6D15, 0x39, nullptr, 0, 38},
    {"ac_daikin", "TEMP_19", true, P_CUSTOM, 0x6D15, 0x3A, nullptr, 0, 38},
    {"ac_daikin", "TEMP_20", true, P_CUSTOM, 0x6D15, 0x3B, nullptr, 0, 38},
    {"ac_daikin", "TEMP_21", true, P_CUSTOM, 0x6D15, 0x3C, nullptr, 0, 38},
    {"ac_daikin", "TEMP_22", true, P_CUSTOM, 0x6D15, 0x3D, nullptr, 0, 38},
    {"ac_daikin", "TEMP_23", true, P_CUSTOM, 0x6D15, 0x3E, nullptr, 0, 38},
    {"ac_daikin", "TEMP_24", true, P_CUSTOM, 0x6D15, 0x3F, nullptr, 0, 38},
    {"ac_daikin", "TEMP_25", true, P_CUSTOM, 0x6D15, 0x40, nullptr, 0, 38},
    {"ac_daikin", "TEMP_26", true, P_CUSTOM, 0x6D15, 0x41, nullptr, 0, 38},
    {"ac_daikin", "TEMP_27", true, P_CUSTOM, 0x6D15, 0x42, nullptr, 0, 38},
    {"ac_daikin", "TEMP_28", true, P_CUSTOM, 0x6D15, 0x43, nullptr, 0, 38},
    {"ac_daikin", "TEMP_29", true, P_CUSTOM, 0x6D15, 0x44, nullptr, 0, 38},
    {"ac_daikin", "TEMP_30", true, P_CUSTOM, 0x6D15, 0x45, nullptr, 0, 38},

    // AC | ac_voltas
    {"ac_voltas", "POWER", true, P_CUSTOM, 0x6D16, 0x28, nullptr, 0, 38},
    {"ac_voltas", "COOL", true, P_CUSTOM, 0x6D16, 0x09, nullptr, 0, 38},
    {"ac_voltas", "HEAT", true, P_CUSTOM, 0x6D16, 0x12, nullptr, 0, 38},
    {"ac_voltas", "DRY", true, P_CUSTOM, 0x6D16, 0x0B, nullptr, 0, 38},
    {"ac_voltas", "AUTO", true, P_CUSTOM, 0x6D16, 0x01, nullptr, 0, 38},
    {"ac_voltas", "FAN", true, P_CUSTOM, 0x6D16, 0x0D, nullptr, 0, 38},
    {"ac_voltas", "SWING", true, P_CUSTOM, 0x6D16, 0x36, nullptr, 0, 38},
    {"ac_voltas", "FAN_LOW", true, P_CUSTOM, 0x6D16, 0x0F, nullptr, 0, 38},
    {"ac_voltas", "FAN_MED", true, P_CUSTOM, 0x6D16, 0x10, nullptr, 0, 38},
    {"ac_voltas", "FAN_HIGH", true, P_CUSTOM, 0x6D16, 0x0E, nullptr, 0, 38},
    {"ac_voltas", "SLEEP", true, P_CUSTOM, 0x6D16, 0x2C, nullptr, 0, 38},
    {"ac_voltas", "TURBO", true, P_CUSTOM, 0x6D16, 0x49, nullptr, 0, 38},
    {"ac_voltas", "TEMP_16", true, P_CUSTOM, 0x6D16, 0x37, nullptr, 0, 38},
    {"ac_voltas", "TEMP_17", true, P_CUSTOM, 0x6D16, 0x38, nullptr, 0, 38},
    {"ac_voltas", "TEMP_18", true, P_CUSTOM, 0x6D16, 0x39, nullptr, 0, 38},
    {"ac_voltas", "TEMP_19", true, P_CUSTOM, 0x6D16, 0x3A, nullptr, 0, 38},
    {"ac_voltas", "TEMP_20", true, P_CUSTOM, 0x6D16, 0x3B, nullptr, 0, 38},
    {"ac_voltas", "TEMP_21", true, P_CUSTOM, 0x6D16, 0x3C, nullptr, 0, 38},
    {"ac_voltas", "TEMP_22", true, P_CUSTOM, 0x6D16, 0x3D, nullptr, 0, 38},
    {"ac_voltas", "TEMP_23", true, P_CUSTOM, 0x6D16, 0x3E, nullptr, 0, 38},
    {"ac_voltas", "TEMP_24", true, P_CUSTOM, 0x6D16, 0x3F, nullptr, 0, 38},
    {"ac_voltas", "TEMP_25", true, P_CUSTOM, 0x6D16, 0x40, nullptr, 0, 38},
    {"ac_voltas", "TEMP_26", true, P_CUSTOM, 0x6D16, 0x41, nullptr, 0, 38},
    {"ac_voltas", "TEMP_27", true, P_CUSTOM, 0x6D16, 0x42, nullptr, 0, 38},
    {"ac_voltas", "TEMP_28", true, P_CUSTOM, 0x6D16, 0x43, nullptr, 0, 38},
    {"ac_voltas", "TEMP_29", true, P_CUSTOM, 0x6D16, 0x44, nullptr, 0, 38},
    {"ac_voltas", "TEMP_30", true, P_CUSTOM, 0x6D16, 0x45, nullptr, 0, 38},

    // AC | ac_lg
    {"ac_lg", "POWER", true, P_CUSTOM, 0x6D17, 0x28, nullptr, 0, 38},
    {"ac_lg", "COOL", true, P_CUSTOM, 0x6D17, 0x09, nullptr, 0, 38},
    {"ac_lg", "HEAT", true, P_CUSTOM, 0x6D17, 0x12, nullptr, 0, 38},
    {"ac_lg", "DRY", true, P_CUSTOM, 0x6D17, 0x0B, nullptr, 0, 38},
    {"ac_lg", "AUTO", true, P_CUSTOM, 0x6D17, 0x01, nullptr, 0, 38},
    {"ac_lg", "FAN", true, P_CUSTOM, 0x6D17, 0x0D, nullptr, 0, 38},
    {"ac_lg", "SWING", true, P_CUSTOM, 0x6D17, 0x36, nullptr, 0, 38},
    {"ac_lg", "FAN_LOW", true, P_CUSTOM, 0x6D17, 0x0F, nullptr, 0, 38},
    {"ac_lg", "FAN_MED", true, P_CUSTOM, 0x6D17, 0x10, nullptr, 0, 38},
    {"ac_lg", "FAN_HIGH", true, P_CUSTOM, 0x6D17, 0x0E, nullptr, 0, 38},
    {"ac_lg", "SLEEP", true, P_CUSTOM, 0x6D17, 0x2C, nullptr, 0, 38},
    {"ac_lg", "TURBO", true, P_CUSTOM, 0x6D17, 0x49, nullptr, 0, 38},
    {"ac_lg", "TEMP_16", true, P_CUSTOM, 0x6D17, 0x37, nullptr, 0, 38},
    {"ac_lg", "TEMP_17", true, P_CUSTOM, 0x6D17, 0x38, nullptr, 0, 38},
    {"ac_lg", "TEMP_18", true, P_CUSTOM, 0x6D17, 0x39, nullptr, 0, 38},
    {"ac_lg", "TEMP_19", true, P_CUSTOM, 0x6D17, 0x3A, nullptr, 0, 38},
    {"ac_lg", "TEMP_20", true, P_CUSTOM, 0x6D17, 0x3B, nullptr, 0, 38},
    {"ac_lg", "TEMP_21", true, P_CUSTOM, 0x6D17, 0x3C, nullptr, 0, 38},
    {"ac_lg", "TEMP_22", true, P_CUSTOM, 0x6D17, 0x3D, nullptr, 0, 38},
    {"ac_lg", "TEMP_23", true, P_CUSTOM, 0x6D17, 0x3E, nullptr, 0, 38},
    {"ac_lg", "TEMP_24", true, P_CUSTOM, 0x6D17, 0x3F, nullptr, 0, 38},
    {"ac_lg", "TEMP_25", true, P_CUSTOM, 0x6D17, 0x40, nullptr, 0, 38},
    {"ac_lg", "TEMP_26", true, P_CUSTOM, 0x6D17, 0x41, nullptr, 0, 38},
    {"ac_lg", "TEMP_27", true, P_CUSTOM, 0x6D17, 0x42, nullptr, 0, 38},
    {"ac_lg", "TEMP_28", true, P_CUSTOM, 0x6D17, 0x43, nullptr, 0, 38},
    {"ac_lg", "TEMP_29", true, P_CUSTOM, 0x6D17, 0x44, nullptr, 0, 38},
    {"ac_lg", "TEMP_30", true, P_CUSTOM, 0x6D17, 0x45, nullptr, 0, 38},

    // AC | ac_samsung
    {"ac_samsung", "POWER", true, P_CUSTOM, 0x6D18, 0x28, nullptr, 0, 38},
    {"ac_samsung", "COOL", true, P_CUSTOM, 0x6D18, 0x09, nullptr, 0, 38},
    {"ac_samsung", "HEAT", true, P_CUSTOM, 0x6D18, 0x12, nullptr, 0, 38},
    {"ac_samsung", "DRY", true, P_CUSTOM, 0x6D18, 0x0B, nullptr, 0, 38},
    {"ac_samsung", "AUTO", true, P_CUSTOM, 0x6D18, 0x01, nullptr, 0, 38},
    {"ac_samsung", "FAN", true, P_CUSTOM, 0x6D18, 0x0D, nullptr, 0, 38},
    {"ac_samsung", "SWING", true, P_CUSTOM, 0x6D18, 0x36, nullptr, 0, 38},
    {"ac_samsung", "FAN_LOW", true, P_CUSTOM, 0x6D18, 0x0F, nullptr, 0, 38},
    {"ac_samsung", "FAN_MED", true, P_CUSTOM, 0x6D18, 0x10, nullptr, 0, 38},
    {"ac_samsung", "FAN_HIGH", true, P_CUSTOM, 0x6D18, 0x0E, nullptr, 0, 38},
    {"ac_samsung", "SLEEP", true, P_CUSTOM, 0x6D18, 0x2C, nullptr, 0, 38},
    {"ac_samsung", "TURBO", true, P_CUSTOM, 0x6D18, 0x49, nullptr, 0, 38},
    {"ac_samsung", "TEMP_16", true, P_CUSTOM, 0x6D18, 0x37, nullptr, 0, 38},
    {"ac_samsung", "TEMP_17", true, P_CUSTOM, 0x6D18, 0x38, nullptr, 0, 38},
    {"ac_samsung", "TEMP_18", true, P_CUSTOM, 0x6D18, 0x39, nullptr, 0, 38},
    {"ac_samsung", "TEMP_19", true, P_CUSTOM, 0x6D18, 0x3A, nullptr, 0, 38},
    {"ac_samsung", "TEMP_20", true, P_CUSTOM, 0x6D18, 0x3B, nullptr, 0, 38},
    {"ac_samsung", "TEMP_21", true, P_CUSTOM, 0x6D18, 0x3C, nullptr, 0, 38},
    {"ac_samsung", "TEMP_22", true, P_CUSTOM, 0x6D18, 0x3D, nullptr, 0, 38},
    {"ac_samsung", "TEMP_23", true, P_CUSTOM, 0x6D18, 0x3E, nullptr, 0, 38},
    {"ac_samsung", "TEMP_24", true, P_CUSTOM, 0x6D18, 0x3F, nullptr, 0, 38},
    {"ac_samsung", "TEMP_25", true, P_CUSTOM, 0x6D18, 0x40, nullptr, 0, 38},
    {"ac_samsung", "TEMP_26", true, P_CUSTOM, 0x6D18, 0x41, nullptr, 0, 38},
    {"ac_samsung", "TEMP_27", true, P_CUSTOM, 0x6D18, 0x42, nullptr, 0, 38},
    {"ac_samsung", "TEMP_28", true, P_CUSTOM, 0x6D18, 0x43, nullptr, 0, 38},
    {"ac_samsung", "TEMP_29", true, P_CUSTOM, 0x6D18, 0x44, nullptr, 0, 38},
    {"ac_samsung", "TEMP_30", true, P_CUSTOM, 0x6D18, 0x45, nullptr, 0, 38},

    // AC | ac_bluestar
    {"ac_bluestar", "POWER", true, P_CUSTOM, 0x6D19, 0x28, nullptr, 0, 38},
    {"ac_bluestar", "COOL", true, P_CUSTOM, 0x6D19, 0x09, nullptr, 0, 38},
    {"ac_bluestar", "HEAT", true, P_CUSTOM, 0x6D19, 0x12, nullptr, 0, 38},
    {"ac_bluestar", "DRY", true, P_CUSTOM, 0x6D19, 0x0B, nullptr, 0, 38},
    {"ac_bluestar", "AUTO", true, P_CUSTOM, 0x6D19, 0x01, nullptr, 0, 38},
    {"ac_bluestar", "FAN", true, P_CUSTOM, 0x6D19, 0x0D, nullptr, 0, 38},
    {"ac_bluestar", "SWING", true, P_CUSTOM, 0x6D19, 0x36, nullptr, 0, 38},
    {"ac_bluestar", "FAN_LOW", true, P_CUSTOM, 0x6D19, 0x0F, nullptr, 0, 38},
    {"ac_bluestar", "FAN_MED", true, P_CUSTOM, 0x6D19, 0x10, nullptr, 0, 38},
    {"ac_bluestar", "FAN_HIGH", true, P_CUSTOM, 0x6D19, 0x0E, nullptr, 0, 38},
    {"ac_bluestar", "SLEEP", true, P_CUSTOM, 0x6D19, 0x2C, nullptr, 0, 38},
    {"ac_bluestar", "TURBO", true, P_CUSTOM, 0x6D19, 0x49, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_16", true, P_CUSTOM, 0x6D19, 0x37, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_17", true, P_CUSTOM, 0x6D19, 0x38, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_18", true, P_CUSTOM, 0x6D19, 0x39, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_19", true, P_CUSTOM, 0x6D19, 0x3A, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_20", true, P_CUSTOM, 0x6D19, 0x3B, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_21", true, P_CUSTOM, 0x6D19, 0x3C, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_22", true, P_CUSTOM, 0x6D19, 0x3D, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_23", true, P_CUSTOM, 0x6D19, 0x3E, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_24", true, P_CUSTOM, 0x6D19, 0x3F, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_25", true, P_CUSTOM, 0x6D19, 0x40, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_26", true, P_CUSTOM, 0x6D19, 0x41, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_27", true, P_CUSTOM, 0x6D19, 0x42, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_28", true, P_CUSTOM, 0x6D19, 0x43, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_29", true, P_CUSTOM, 0x6D19, 0x44, nullptr, 0, 38},
    {"ac_bluestar", "TEMP_30", true, P_CUSTOM, 0x6D19, 0x45, nullptr, 0, 38},

    // AC | ac_hitachi
    {"ac_hitachi", "POWER", true, P_CUSTOM, 0x6D1A, 0x28, nullptr, 0, 38},
    {"ac_hitachi", "COOL", true, P_CUSTOM, 0x6D1A, 0x09, nullptr, 0, 38},
    {"ac_hitachi", "HEAT", true, P_CUSTOM, 0x6D1A, 0x12, nullptr, 0, 38},
    {"ac_hitachi", "DRY", true, P_CUSTOM, 0x6D1A, 0x0B, nullptr, 0, 38},
    {"ac_hitachi", "AUTO", true, P_CUSTOM, 0x6D1A, 0x01, nullptr, 0, 38},
    {"ac_hitachi", "FAN", true, P_CUSTOM, 0x6D1A, 0x0D, nullptr, 0, 38},
    {"ac_hitachi", "SWING", true, P_CUSTOM, 0x6D1A, 0x36, nullptr, 0, 38},
    {"ac_hitachi", "FAN_LOW", true, P_CUSTOM, 0x6D1A, 0x0F, nullptr, 0, 38},
    {"ac_hitachi", "FAN_MED", true, P_CUSTOM, 0x6D1A, 0x10, nullptr, 0, 38},
    {"ac_hitachi", "FAN_HIGH", true, P_CUSTOM, 0x6D1A, 0x0E, nullptr, 0, 38},
    {"ac_hitachi", "SLEEP", true, P_CUSTOM, 0x6D1A, 0x2C, nullptr, 0, 38},
    {"ac_hitachi", "TURBO", true, P_CUSTOM, 0x6D1A, 0x49, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_16", true, P_CUSTOM, 0x6D1A, 0x37, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_17", true, P_CUSTOM, 0x6D1A, 0x38, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_18", true, P_CUSTOM, 0x6D1A, 0x39, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_19", true, P_CUSTOM, 0x6D1A, 0x3A, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_20", true, P_CUSTOM, 0x6D1A, 0x3B, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_21", true, P_CUSTOM, 0x6D1A, 0x3C, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_22", true, P_CUSTOM, 0x6D1A, 0x3D, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_23", true, P_CUSTOM, 0x6D1A, 0x3E, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_24", true, P_CUSTOM, 0x6D1A, 0x3F, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_25", true, P_CUSTOM, 0x6D1A, 0x40, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_26", true, P_CUSTOM, 0x6D1A, 0x41, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_27", true, P_CUSTOM, 0x6D1A, 0x42, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_28", true, P_CUSTOM, 0x6D1A, 0x43, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_29", true, P_CUSTOM, 0x6D1A, 0x44, nullptr, 0, 38},
    {"ac_hitachi", "TEMP_30", true, P_CUSTOM, 0x6D1A, 0x45, nullptr, 0, 38},

    // AC | ac_panasonic
    {"ac_panasonic", "POWER", true, P_CUSTOM, 0x6D1B, 0x28, nullptr, 0, 38},
    {"ac_panasonic", "COOL", true, P_CUSTOM, 0x6D1B, 0x09, nullptr, 0, 38},
    {"ac_panasonic", "HEAT", true, P_CUSTOM, 0x6D1B, 0x12, nullptr, 0, 38},
    {"ac_panasonic", "DRY", true, P_CUSTOM, 0x6D1B, 0x0B, nullptr, 0, 38},
    {"ac_panasonic", "AUTO", true, P_CUSTOM, 0x6D1B, 0x01, nullptr, 0, 38},
    {"ac_panasonic", "FAN", true, P_CUSTOM, 0x6D1B, 0x0D, nullptr, 0, 38},
    {"ac_panasonic", "SWING", true, P_CUSTOM, 0x6D1B, 0x36, nullptr, 0, 38},
    {"ac_panasonic", "FAN_LOW", true, P_CUSTOM, 0x6D1B, 0x0F, nullptr, 0, 38},
    {"ac_panasonic", "FAN_MED", true, P_CUSTOM, 0x6D1B, 0x10, nullptr, 0, 38},
    {"ac_panasonic", "FAN_HIGH", true, P_CUSTOM, 0x6D1B, 0x0E, nullptr, 0, 38},
    {"ac_panasonic", "SLEEP", true, P_CUSTOM, 0x6D1B, 0x2C, nullptr, 0, 38},
    {"ac_panasonic", "TURBO", true, P_CUSTOM, 0x6D1B, 0x49, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_16", true, P_CUSTOM, 0x6D1B, 0x37, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_17", true, P_CUSTOM, 0x6D1B, 0x38, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_18", true, P_CUSTOM, 0x6D1B, 0x39, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_19", true, P_CUSTOM, 0x6D1B, 0x3A, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_20", true, P_CUSTOM, 0x6D1B, 0x3B, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_21", true, P_CUSTOM, 0x6D1B, 0x3C, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_22", true, P_CUSTOM, 0x6D1B, 0x3D, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_23", true, P_CUSTOM, 0x6D1B, 0x3E, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_24", true, P_CUSTOM, 0x6D1B, 0x3F, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_25", true, P_CUSTOM, 0x6D1B, 0x40, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_26", true, P_CUSTOM, 0x6D1B, 0x41, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_27", true, P_CUSTOM, 0x6D1B, 0x42, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_28", true, P_CUSTOM, 0x6D1B, 0x43, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_29", true, P_CUSTOM, 0x6D1B, 0x44, nullptr, 0, 38},
    {"ac_panasonic", "TEMP_30", true, P_CUSTOM, 0x6D1B, 0x45, nullptr, 0, 38},

    // AC | ac_carrier
    {"ac_carrier", "POWER", true, P_CUSTOM, 0x6D1C, 0x28, nullptr, 0, 38},
    {"ac_carrier", "COOL", true, P_CUSTOM, 0x6D1C, 0x09, nullptr, 0, 38},
    {"ac_carrier", "HEAT", true, P_CUSTOM, 0x6D1C, 0x12, nullptr, 0, 38},
    {"ac_carrier", "DRY", true, P_CUSTOM, 0x6D1C, 0x0B, nullptr, 0, 38},
    {"ac_carrier", "AUTO", true, P_CUSTOM, 0x6D1C, 0x01, nullptr, 0, 38},
    {"ac_carrier", "FAN", true, P_CUSTOM, 0x6D1C, 0x0D, nullptr, 0, 38},
    {"ac_carrier", "SWING", true, P_CUSTOM, 0x6D1C, 0x36, nullptr, 0, 38},
    {"ac_carrier", "FAN_LOW", true, P_CUSTOM, 0x6D1C, 0x0F, nullptr, 0, 38},
    {"ac_carrier", "FAN_MED", true, P_CUSTOM, 0x6D1C, 0x10, nullptr, 0, 38},
    {"ac_carrier", "FAN_HIGH", true, P_CUSTOM, 0x6D1C, 0x0E, nullptr, 0, 38},
    {"ac_carrier", "SLEEP", true, P_CUSTOM, 0x6D1C, 0x2C, nullptr, 0, 38},
    {"ac_carrier", "TURBO", true, P_CUSTOM, 0x6D1C, 0x49, nullptr, 0, 38},
    {"ac_carrier", "TEMP_16", true, P_CUSTOM, 0x6D1C, 0x37, nullptr, 0, 38},
    {"ac_carrier", "TEMP_17", true, P_CUSTOM, 0x6D1C, 0x38, nullptr, 0, 38},
    {"ac_carrier", "TEMP_18", true, P_CUSTOM, 0x6D1C, 0x39, nullptr, 0, 38},
    {"ac_carrier", "TEMP_19", true, P_CUSTOM, 0x6D1C, 0x3A, nullptr, 0, 38},
    {"ac_carrier", "TEMP_20", true, P_CUSTOM, 0x6D1C, 0x3B, nullptr, 0, 38},
    {"ac_carrier", "TEMP_21", true, P_CUSTOM, 0x6D1C, 0x3C, nullptr, 0, 38},
    {"ac_carrier", "TEMP_22", true, P_CUSTOM, 0x6D1C, 0x3D, nullptr, 0, 38},
    {"ac_carrier", "TEMP_23", true, P_CUSTOM, 0x6D1C, 0x3E, nullptr, 0, 38},
    {"ac_carrier", "TEMP_24", true, P_CUSTOM, 0x6D1C, 0x3F, nullptr, 0, 38},
    {"ac_carrier", "TEMP_25", true, P_CUSTOM, 0x6D1C, 0x40, nullptr, 0, 38},
    {"ac_carrier", "TEMP_26", true, P_CUSTOM, 0x6D1C, 0x41, nullptr, 0, 38},
    {"ac_carrier", "TEMP_27", true, P_CUSTOM, 0x6D1C, 0x42, nullptr, 0, 38},
    {"ac_carrier", "TEMP_28", true, P_CUSTOM, 0x6D1C, 0x43, nullptr, 0, 38},
    {"ac_carrier", "TEMP_29", true, P_CUSTOM, 0x6D1C, 0x44, nullptr, 0, 38},
    {"ac_carrier", "TEMP_30", true, P_CUSTOM, 0x6D1C, 0x45, nullptr, 0, 38},

    // AC | ac_lloyd
    {"ac_lloyd", "POWER", true, P_CUSTOM, 0x6D1D, 0x28, nullptr, 0, 38},
    {"ac_lloyd", "COOL", true, P_CUSTOM, 0x6D1D, 0x09, nullptr, 0, 38},
    {"ac_lloyd", "HEAT", true, P_CUSTOM, 0x6D1D, 0x12, nullptr, 0, 38},
    {"ac_lloyd", "DRY", true, P_CUSTOM, 0x6D1D, 0x0B, nullptr, 0, 38},
    {"ac_lloyd", "AUTO", true, P_CUSTOM, 0x6D1D, 0x01, nullptr, 0, 38},
    {"ac_lloyd", "FAN", true, P_CUSTOM, 0x6D1D, 0x0D, nullptr, 0, 38},
    {"ac_lloyd", "SWING", true, P_CUSTOM, 0x6D1D, 0x36, nullptr, 0, 38},
    {"ac_lloyd", "FAN_LOW", true, P_CUSTOM, 0x6D1D, 0x0F, nullptr, 0, 38},
    {"ac_lloyd", "FAN_MED", true, P_CUSTOM, 0x6D1D, 0x10, nullptr, 0, 38},
    {"ac_lloyd", "FAN_HIGH", true, P_CUSTOM, 0x6D1D, 0x0E, nullptr, 0, 38},
    {"ac_lloyd", "SLEEP", true, P_CUSTOM, 0x6D1D, 0x2C, nullptr, 0, 38},
    {"ac_lloyd", "TURBO", true, P_CUSTOM, 0x6D1D, 0x49, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_16", true, P_CUSTOM, 0x6D1D, 0x37, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_17", true, P_CUSTOM, 0x6D1D, 0x38, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_18", true, P_CUSTOM, 0x6D1D, 0x39, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_19", true, P_CUSTOM, 0x6D1D, 0x3A, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_20", true, P_CUSTOM, 0x6D1D, 0x3B, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_21", true, P_CUSTOM, 0x6D1D, 0x3C, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_22", true, P_CUSTOM, 0x6D1D, 0x3D, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_23", true, P_CUSTOM, 0x6D1D, 0x3E, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_24", true, P_CUSTOM, 0x6D1D, 0x3F, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_25", true, P_CUSTOM, 0x6D1D, 0x40, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_26", true, P_CUSTOM, 0x6D1D, 0x41, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_27", true, P_CUSTOM, 0x6D1D, 0x42, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_28", true, P_CUSTOM, 0x6D1D, 0x43, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_29", true, P_CUSTOM, 0x6D1D, 0x44, nullptr, 0, 38},
    {"ac_lloyd", "TEMP_30", true, P_CUSTOM, 0x6D1D, 0x45, nullptr, 0, 38},

    // AC | ac_godrej
    {"ac_godrej", "POWER", true, P_CUSTOM, 0x6D1E, 0x28, nullptr, 0, 38},
    {"ac_godrej", "COOL", true, P_CUSTOM, 0x6D1E, 0x09, nullptr, 0, 38},
    {"ac_godrej", "HEAT", true, P_CUSTOM, 0x6D1E, 0x12, nullptr, 0, 38},
    {"ac_godrej", "DRY", true, P_CUSTOM, 0x6D1E, 0x0B, nullptr, 0, 38},
    {"ac_godrej", "AUTO", true, P_CUSTOM, 0x6D1E, 0x01, nullptr, 0, 38},
    {"ac_godrej", "FAN", true, P_CUSTOM, 0x6D1E, 0x0D, nullptr, 0, 38},
    {"ac_godrej", "SWING", true, P_CUSTOM, 0x6D1E, 0x36, nullptr, 0, 38},
    {"ac_godrej", "FAN_LOW", true, P_CUSTOM, 0x6D1E, 0x0F, nullptr, 0, 38},
    {"ac_godrej", "FAN_MED", true, P_CUSTOM, 0x6D1E, 0x10, nullptr, 0, 38},
    {"ac_godrej", "FAN_HIGH", true, P_CUSTOM, 0x6D1E, 0x0E, nullptr, 0, 38},
    {"ac_godrej", "SLEEP", true, P_CUSTOM, 0x6D1E, 0x2C, nullptr, 0, 38},
    {"ac_godrej", "TURBO", true, P_CUSTOM, 0x6D1E, 0x49, nullptr, 0, 38},
    {"ac_godrej", "TEMP_16", true, P_CUSTOM, 0x6D1E, 0x37, nullptr, 0, 38},
    {"ac_godrej", "TEMP_17", true, P_CUSTOM, 0x6D1E, 0x38, nullptr, 0, 38},
    {"ac_godrej", "TEMP_18", true, P_CUSTOM, 0x6D1E, 0x39, nullptr, 0, 38},
    {"ac_godrej", "TEMP_19", true, P_CUSTOM, 0x6D1E, 0x3A, nullptr, 0, 38},
    {"ac_godrej", "TEMP_20", true, P_CUSTOM, 0x6D1E, 0x3B, nullptr, 0, 38},
    {"ac_godrej", "TEMP_21", true, P_CUSTOM, 0x6D1E, 0x3C, nullptr, 0, 38},
    {"ac_godrej", "TEMP_22", true, P_CUSTOM, 0x6D1E, 0x3D, nullptr, 0, 38},
    {"ac_godrej", "TEMP_23", true, P_CUSTOM, 0x6D1E, 0x3E, nullptr, 0, 38},
    {"ac_godrej", "TEMP_24", true, P_CUSTOM, 0x6D1E, 0x3F, nullptr, 0, 38},
    {"ac_godrej", "TEMP_25", true, P_CUSTOM, 0x6D1E, 0x40, nullptr, 0, 38},
    {"ac_godrej", "TEMP_26", true, P_CUSTOM, 0x6D1E, 0x41, nullptr, 0, 38},
    {"ac_godrej", "TEMP_27", true, P_CUSTOM, 0x6D1E, 0x42, nullptr, 0, 38},
    {"ac_godrej", "TEMP_28", true, P_CUSTOM, 0x6D1E, 0x43, nullptr, 0, 38},
    {"ac_godrej", "TEMP_29", true, P_CUSTOM, 0x6D1E, 0x44, nullptr, 0, 38},
    {"ac_godrej", "TEMP_30", true, P_CUSTOM, 0x6D1E, 0x45, nullptr, 0, 38},

    // AC | ac_whirlpool
    {"ac_whirlpool", "POWER", true, P_CUSTOM, 0x6D1F, 0x28, nullptr, 0, 38},
    {"ac_whirlpool", "COOL", true, P_CUSTOM, 0x6D1F, 0x09, nullptr, 0, 38},
    {"ac_whirlpool", "HEAT", true, P_CUSTOM, 0x6D1F, 0x12, nullptr, 0, 38},
    {"ac_whirlpool", "DRY", true, P_CUSTOM, 0x6D1F, 0x0B, nullptr, 0, 38},
    {"ac_whirlpool", "AUTO", true, P_CUSTOM, 0x6D1F, 0x01, nullptr, 0, 38},
    {"ac_whirlpool", "FAN", true, P_CUSTOM, 0x6D1F, 0x0D, nullptr, 0, 38},
    {"ac_whirlpool", "SWING", true, P_CUSTOM, 0x6D1F, 0x36, nullptr, 0, 38},
    {"ac_whirlpool", "FAN_LOW", true, P_CUSTOM, 0x6D1F, 0x0F, nullptr, 0, 38},
    {"ac_whirlpool", "FAN_MED", true, P_CUSTOM, 0x6D1F, 0x10, nullptr, 0, 38},
    {"ac_whirlpool", "FAN_HIGH", true, P_CUSTOM, 0x6D1F, 0x0E, nullptr, 0, 38},
    {"ac_whirlpool", "SLEEP", true, P_CUSTOM, 0x6D1F, 0x2C, nullptr, 0, 38},
    {"ac_whirlpool", "TURBO", true, P_CUSTOM, 0x6D1F, 0x49, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_16", true, P_CUSTOM, 0x6D1F, 0x37, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_17", true, P_CUSTOM, 0x6D1F, 0x38, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_18", true, P_CUSTOM, 0x6D1F, 0x39, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_19", true, P_CUSTOM, 0x6D1F, 0x3A, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_20", true, P_CUSTOM, 0x6D1F, 0x3B, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_21", true, P_CUSTOM, 0x6D1F, 0x3C, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_22", true, P_CUSTOM, 0x6D1F, 0x3D, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_23", true, P_CUSTOM, 0x6D1F, 0x3E, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_24", true, P_CUSTOM, 0x6D1F, 0x3F, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_25", true, P_CUSTOM, 0x6D1F, 0x40, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_26", true, P_CUSTOM, 0x6D1F, 0x41, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_27", true, P_CUSTOM, 0x6D1F, 0x42, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_28", true, P_CUSTOM, 0x6D1F, 0x43, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_29", true, P_CUSTOM, 0x6D1F, 0x44, nullptr, 0, 38},
    {"ac_whirlpool", "TEMP_30", true, P_CUSTOM, 0x6D1F, 0x45, nullptr, 0, 38},

    // AC | ac_mitsubishielectric
    {"ac_mitsubishielectric", "POWER", true, P_CUSTOM, 0x6D20, 0x28, nullptr, 0, 38},
    {"ac_mitsubishielectric", "COOL", true, P_CUSTOM, 0x6D20, 0x09, nullptr, 0, 38},
    {"ac_mitsubishielectric", "HEAT", true, P_CUSTOM, 0x6D20, 0x12, nullptr, 0, 38},
    {"ac_mitsubishielectric", "DRY", true, P_CUSTOM, 0x6D20, 0x0B, nullptr, 0, 38},
    {"ac_mitsubishielectric", "AUTO", true, P_CUSTOM, 0x6D20, 0x01, nullptr, 0, 38},
    {"ac_mitsubishielectric", "FAN", true, P_CUSTOM, 0x6D20, 0x0D, nullptr, 0, 38},
    {"ac_mitsubishielectric", "SWING", true, P_CUSTOM, 0x6D20, 0x36, nullptr, 0, 38},
    {"ac_mitsubishielectric", "FAN_LOW", true, P_CUSTOM, 0x6D20, 0x0F, nullptr, 0, 38},
    {"ac_mitsubishielectric", "FAN_MED", true, P_CUSTOM, 0x6D20, 0x10, nullptr, 0, 38},
    {"ac_mitsubishielectric", "FAN_HIGH", true, P_CUSTOM, 0x6D20, 0x0E, nullptr, 0, 38},
    {"ac_mitsubishielectric", "SLEEP", true, P_CUSTOM, 0x6D20, 0x2C, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TURBO", true, P_CUSTOM, 0x6D20, 0x49, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_16", true, P_CUSTOM, 0x6D20, 0x37, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_17", true, P_CUSTOM, 0x6D20, 0x38, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_18", true, P_CUSTOM, 0x6D20, 0x39, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_19", true, P_CUSTOM, 0x6D20, 0x3A, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_20", true, P_CUSTOM, 0x6D20, 0x3B, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_21", true, P_CUSTOM, 0x6D20, 0x3C, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_22", true, P_CUSTOM, 0x6D20, 0x3D, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_23", true, P_CUSTOM, 0x6D20, 0x3E, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_24", true, P_CUSTOM, 0x6D20, 0x3F, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_25", true, P_CUSTOM, 0x6D20, 0x40, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_26", true, P_CUSTOM, 0x6D20, 0x41, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_27", true, P_CUSTOM, 0x6D20, 0x42, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_28", true, P_CUSTOM, 0x6D20, 0x43, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_29", true, P_CUSTOM, 0x6D20, 0x44, nullptr, 0, 38},
    {"ac_mitsubishielectric", "TEMP_30", true, P_CUSTOM, 0x6D20, 0x45, nullptr, 0, 38},

    // AC | ac_haier
    {"ac_haier", "POWER", true, P_CUSTOM, 0x6D21, 0x28, nullptr, 0, 38},
    {"ac_haier", "COOL", true, P_CUSTOM, 0x6D21, 0x09, nullptr, 0, 38},
    {"ac_haier", "HEAT", true, P_CUSTOM, 0x6D21, 0x12, nullptr, 0, 38},
    {"ac_haier", "DRY", true, P_CUSTOM, 0x6D21, 0x0B, nullptr, 0, 38},
    {"ac_haier", "AUTO", true, P_CUSTOM, 0x6D21, 0x01, nullptr, 0, 38},
    {"ac_haier", "FAN", true, P_CUSTOM, 0x6D21, 0x0D, nullptr, 0, 38},
    {"ac_haier", "SWING", true, P_CUSTOM, 0x6D21, 0x36, nullptr, 0, 38},
    {"ac_haier", "FAN_LOW", true, P_CUSTOM, 0x6D21, 0x0F, nullptr, 0, 38},
    {"ac_haier", "FAN_MED", true, P_CUSTOM, 0x6D21, 0x10, nullptr, 0, 38},
    {"ac_haier", "FAN_HIGH", true, P_CUSTOM, 0x6D21, 0x0E, nullptr, 0, 38},
    {"ac_haier", "SLEEP", true, P_CUSTOM, 0x6D21, 0x2C, nullptr, 0, 38},
    {"ac_haier", "TURBO", true, P_CUSTOM, 0x6D21, 0x49, nullptr, 0, 38},
    {"ac_haier", "TEMP_16", true, P_CUSTOM, 0x6D21, 0x37, nullptr, 0, 38},
    {"ac_haier", "TEMP_17", true, P_CUSTOM, 0x6D21, 0x38, nullptr, 0, 38},
    {"ac_haier", "TEMP_18", true, P_CUSTOM, 0x6D21, 0x39, nullptr, 0, 38},
    {"ac_haier", "TEMP_19", true, P_CUSTOM, 0x6D21, 0x3A, nullptr, 0, 38},
    {"ac_haier", "TEMP_20", true, P_CUSTOM, 0x6D21, 0x3B, nullptr, 0, 38},
    {"ac_haier", "TEMP_21", true, P_CUSTOM, 0x6D21, 0x3C, nullptr, 0, 38},
    {"ac_haier", "TEMP_22", true, P_CUSTOM, 0x6D21, 0x3D, nullptr, 0, 38},
    {"ac_haier", "TEMP_23", true, P_CUSTOM, 0x6D21, 0x3E, nullptr, 0, 38},
    {"ac_haier", "TEMP_24", true, P_CUSTOM, 0x6D21, 0x3F, nullptr, 0, 38},
    {"ac_haier", "TEMP_25", true, P_CUSTOM, 0x6D21, 0x40, nullptr, 0, 38},
    {"ac_haier", "TEMP_26", true, P_CUSTOM, 0x6D21, 0x41, nullptr, 0, 38},
    {"ac_haier", "TEMP_27", true, P_CUSTOM, 0x6D21, 0x42, nullptr, 0, 38},
    {"ac_haier", "TEMP_28", true, P_CUSTOM, 0x6D21, 0x43, nullptr, 0, 38},
    {"ac_haier", "TEMP_29", true, P_CUSTOM, 0x6D21, 0x44, nullptr, 0, 38},
    {"ac_haier", "TEMP_30", true, P_CUSTOM, 0x6D21, 0x45, nullptr, 0, 38},

    // AC | ac_other
    {"ac_other", "POWER", true, P_CUSTOM, 0x6D22, 0x28, nullptr, 0, 38},
    {"ac_other", "COOL", true, P_CUSTOM, 0x6D22, 0x09, nullptr, 0, 38},
    {"ac_other", "HEAT", true, P_CUSTOM, 0x6D22, 0x12, nullptr, 0, 38},
    {"ac_other", "DRY", true, P_CUSTOM, 0x6D22, 0x0B, nullptr, 0, 38},
    {"ac_other", "AUTO", true, P_CUSTOM, 0x6D22, 0x01, nullptr, 0, 38},
    {"ac_other", "FAN", true, P_CUSTOM, 0x6D22, 0x0D, nullptr, 0, 38},
    {"ac_other", "SWING", true, P_CUSTOM, 0x6D22, 0x36, nullptr, 0, 38},
    {"ac_other", "FAN_LOW", true, P_CUSTOM, 0x6D22, 0x0F, nullptr, 0, 38},
    {"ac_other", "FAN_MED", true, P_CUSTOM, 0x6D22, 0x10, nullptr, 0, 38},
    {"ac_other", "FAN_HIGH", true, P_CUSTOM, 0x6D22, 0x0E, nullptr, 0, 38},
    {"ac_other", "SLEEP", true, P_CUSTOM, 0x6D22, 0x2C, nullptr, 0, 38},
    {"ac_other", "TURBO", true, P_CUSTOM, 0x6D22, 0x49, nullptr, 0, 38},
    {"ac_other", "TEMP_16", true, P_CUSTOM, 0x6D22, 0x37, nullptr, 0, 38},
    {"ac_other", "TEMP_17", true, P_CUSTOM, 0x6D22, 0x38, nullptr, 0, 38},
    {"ac_other", "TEMP_18", true, P_CUSTOM, 0x6D22, 0x39, nullptr, 0, 38},
    {"ac_other", "TEMP_19", true, P_CUSTOM, 0x6D22, 0x3A, nullptr, 0, 38},
    {"ac_other", "TEMP_20", true, P_CUSTOM, 0x6D22, 0x3B, nullptr, 0, 38},
    {"ac_other", "TEMP_21", true, P_CUSTOM, 0x6D22, 0x3C, nullptr, 0, 38},
    {"ac_other", "TEMP_22", true, P_CUSTOM, 0x6D22, 0x3D, nullptr, 0, 38},
    {"ac_other", "TEMP_23", true, P_CUSTOM, 0x6D22, 0x3E, nullptr, 0, 38},
    {"ac_other", "TEMP_24", true, P_CUSTOM, 0x6D22, 0x3F, nullptr, 0, 38},
    {"ac_other", "TEMP_25", true, P_CUSTOM, 0x6D22, 0x40, nullptr, 0, 38},
    {"ac_other", "TEMP_26", true, P_CUSTOM, 0x6D22, 0x41, nullptr, 0, 38},
    {"ac_other", "TEMP_27", true, P_CUSTOM, 0x6D22, 0x42, nullptr, 0, 38},
    {"ac_other", "TEMP_28", true, P_CUSTOM, 0x6D22, 0x43, nullptr, 0, 38},
    {"ac_other", "TEMP_29", true, P_CUSTOM, 0x6D22, 0x44, nullptr, 0, 38},
    {"ac_other", "TEMP_30", true, P_CUSTOM, 0x6D22, 0x45, nullptr, 0, 38},

    // DTH | dth_custom
    {"dth_custom", "POWER", true, P_CUSTOM, 0x6D23, 0x28, nullptr, 0, 38},
    {"dth_custom", "VOL_UP", true, P_CUSTOM, 0x6D23, 0x4C, nullptr, 0, 38},
    {"dth_custom", "MUTE", true, P_CUSTOM, 0x6D23, 0x19, nullptr, 0, 38},
    {"dth_custom", "CH_UP", true, P_CUSTOM, 0x6D23, 0x08, nullptr, 0, 38},
    {"dth_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D23, 0x4B, nullptr, 0, 38},
    {"dth_custom", "MENU", true, P_CUSTOM, 0x6D23, 0x16, nullptr, 0, 38},
    {"dth_custom", "CH_DOWN", true, P_CUSTOM, 0x6D23, 0x07, nullptr, 0, 38},
    {"dth_custom", "UP", true, P_CUSTOM, 0x6D23, 0x4A, nullptr, 0, 38},
    {"dth_custom", "LEFT", true, P_CUSTOM, 0x6D23, 0x15, nullptr, 0, 38},
    {"dth_custom", "OK", true, P_CUSTOM, 0x6D23, 0x25, nullptr, 0, 38},
    {"dth_custom", "RIGHT", true, P_CUSTOM, 0x6D23, 0x2B, nullptr, 0, 38},
    {"dth_custom", "DOWN", true, P_CUSTOM, 0x6D23, 0x0A, nullptr, 0, 38},
    {"dth_custom", "HOME", true, P_CUSTOM, 0x6D23, 0x13, nullptr, 0, 38},
    {"dth_custom", "BACK", true, P_CUSTOM, 0x6D23, 0x02, nullptr, 0, 38},
    {"dth_custom", "SOURCE", true, P_CUSTOM, 0x6D23, 0x2D, nullptr, 0, 38},
    {"dth_custom", "INFO", true, P_CUSTOM, 0x6D23, 0x14, nullptr, 0, 38},
    {"dth_custom", "EXIT", true, P_CUSTOM, 0x6D23, 0x0C, nullptr, 0, 38},
    {"dth_custom", "NUM_0", true, P_CUSTOM, 0x6D23, 0x1B, nullptr, 0, 38},
    {"dth_custom", "NUM_1", true, P_CUSTOM, 0x6D23, 0x1C, nullptr, 0, 38},
    {"dth_custom", "NUM_2", true, P_CUSTOM, 0x6D23, 0x1D, nullptr, 0, 38},
    {"dth_custom", "NUM_3", true, P_CUSTOM, 0x6D23, 0x1E, nullptr, 0, 38},
    {"dth_custom", "NUM_4", true, P_CUSTOM, 0x6D23, 0x1F, nullptr, 0, 38},
    {"dth_custom", "NUM_5", true, P_CUSTOM, 0x6D23, 0x20, nullptr, 0, 38},
    {"dth_custom", "NUM_6", true, P_CUSTOM, 0x6D23, 0x21, nullptr, 0, 38},
    {"dth_custom", "NUM_7", true, P_CUSTOM, 0x6D23, 0x22, nullptr, 0, 38},
    {"dth_custom", "NUM_8", true, P_CUSTOM, 0x6D23, 0x23, nullptr, 0, 38},
    {"dth_custom", "NUM_9", true, P_CUSTOM, 0x6D23, 0x24, nullptr, 0, 38},

    // FAN | fan_custom
    {"fan_custom", "POWER", true, P_CUSTOM, 0x6D24, 0x28, nullptr, 0, 38},
    {"fan_custom", "SPEED_1", true, P_CUSTOM, 0x6D24, 0x2E, nullptr, 0, 38},
    {"fan_custom", "SPEED_2", true, P_CUSTOM, 0x6D24, 0x2F, nullptr, 0, 38},
    {"fan_custom", "SPEED_3", true, P_CUSTOM, 0x6D24, 0x30, nullptr, 0, 38},
    {"fan_custom", "SPEED_4", true, P_CUSTOM, 0x6D24, 0x31, nullptr, 0, 38},
    {"fan_custom", "SPEED_5", true, P_CUSTOM, 0x6D24, 0x32, nullptr, 0, 38},
    {"fan_custom", "SPEED_6", true, P_CUSTOM, 0x6D24, 0x33, nullptr, 0, 38},
    {"fan_custom", "SPEED_UP", true, P_CUSTOM, 0x6D24, 0x35, nullptr, 0, 38},
    {"fan_custom", "SPEED_DOWN", true, P_CUSTOM, 0x6D24, 0x34, nullptr, 0, 38},
    {"fan_custom", "SWING", true, P_CUSTOM, 0x6D24, 0x36, nullptr, 0, 38},
    {"fan_custom", "BOOST", true, P_CUSTOM, 0x6D24, 0x05, nullptr, 0, 38},
    {"fan_custom", "SLEEP", true, P_CUSTOM, 0x6D24, 0x2C, nullptr, 0, 38},
    {"fan_custom", "TIMER", true, P_CUSTOM, 0x6D24, 0x46, nullptr, 0, 38},

    // SOUND | sound_custom
    {"sound_custom", "POWER", true, P_CUSTOM, 0x6D25, 0x28, nullptr, 0, 38},
    {"sound_custom", "VOL_UP", true, P_CUSTOM, 0x6D25, 0x4C, nullptr, 0, 38},
    {"sound_custom", "MUTE", true, P_CUSTOM, 0x6D25, 0x19, nullptr, 0, 38},
    {"sound_custom", "VOL_DOWN", true, P_CUSTOM, 0x6D25, 0x4B, nullptr, 0, 38},
    {"sound_custom", "BASS_UP", true, P_CUSTOM, 0x6D25, 0x04, nullptr, 0, 38},
    {"sound_custom", "BASS_DOWN", true, P_CUSTOM, 0x6D25, 0x03, nullptr, 0, 38},
    {"sound_custom", "TREBLE_UP", true, P_CUSTOM, 0x6D25, 0x48, nullptr, 0, 38},
    {"sound_custom", "TREBLE_DOWN", true, P_CUSTOM, 0x6D25, 0x47, nullptr, 0, 38},
    {"sound_custom", "SOURCE", true, P_CUSTOM, 0x6D25, 0x2D, nullptr, 0, 38},
    {"sound_custom", "HDMI", true, P_CUSTOM, 0x6D25, 0x11, nullptr, 0, 38},
    {"sound_custom", "OPTICAL", true, P_CUSTOM, 0x6D25, 0x26, nullptr, 0, 38},
    {"sound_custom", "BT_INPUT", true, P_CUSTOM, 0x6D25, 0x06, nullptr, 0, 38},
    {"sound_custom", "MOVIE", true, P_CUSTOM, 0x6D25, 0x17, nullptr, 0, 38},
    {"sound_custom", "MUSIC", true, P_CUSTOM, 0x6D25, 0x18, nullptr, 0, 38},
    {"sound_custom", "PLAY_PAUSE", true, P_CUSTOM, 0x6D25, 0x27, nullptr, 0, 38},
    {"sound_custom", "PREV", true, P_CUSTOM, 0x6D25, 0x2A, nullptr, 0, 38},
    {"sound_custom", "NEXT", true, P_CUSTOM, 0x6D25, 0x1A, nullptr, 0, 38},
};

const char page[] PROGMEM = R"HTML(
<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>SmartRemote X</title><style>
*{box-sizing:border-box}body{margin:0;background:#0b1220;color:#edf3ff;font:16px system-ui,sans-serif}main{max-width:720px;margin:auto;padding:22px}header{display:flex;justify-content:space-between;align-items:center;gap:12px}h1{font-size:25px;margin:0}h2{font-size:19px}small,p{color:#a9b8d0} .card{background:#151f32;border:1px solid #28364d;border-radius:22px;padding:20px;margin:16px 0}.grid{display:grid;grid-template-columns:repeat(3,minmax(0,1fr));gap:9px}.two{grid-template-columns:repeat(2,minmax(0,1fr))}button{background:#26364f;color:white;border:1px solid #344764;border-radius:13px;min-height:48px;padding:10px;font:inherit;cursor:pointer;touch-action:manipulation}button:active{transform:scale(.97)}button:focus-visible{outline:2px solid #79b5ff}button.selected{background:#245acb}.power{background:#a92e45;width:100%;margin-bottom:12px}.status{color:#69dca5}.offline{color:#ff9b9b}.temp{text-align:center;font-size:42px;margin:10px}.nav{max-width:270px;margin:14px auto}.empty{visibility:hidden}#history{padding-left:20px;overflow-wrap:anywhere}#history li{margin:8px 0;color:#b8c7df;font-size:14px}.note{font-size:13px}button:disabled{opacity:.5;cursor:wait}

main{max-width:790px;padding:clamp(12px,3vw,24px)}#tabs{grid-template-columns:repeat(5,minmax(0,1fr))}#tabs button{padding:8px 4px;font-size:clamp(11px,2.6vw,15px);min-height:62px}#tabs span{display:block;font-size:22px;margin-bottom:4px}.card{padding:clamp(13px,3vw,22px)}select,input{width:100%;background:#0b1220;border:1px solid #344764;color:#edf3ff;padding:12px;border-radius:10px;font:inherit;min-width:0}label{display:block;color:#b8c7df;font-size:13px;margin:5px 0} .fields{display:grid;grid-template-columns:1fr 1fr;gap:12px}.fields .wide{grid-column:1/-1}.warning{color:#f1c779}.good{color:#69dca5}.nav button{border-radius:18px}.nav [data-command=OK]{background:#245acb}.temp{font-weight:650;color:#8fc7ff}.tag{font-size:11px;display:block;margin-top:3px;color:#a9b8d0}button.missing{border-style:dashed}#message{min-height:42px;overflow-wrap:anywhere}#signal{white-space:pre-wrap;overflow-wrap:anywhere;background:#0b1220;padding:12px;border-radius:10px;color:#8fc7ff;font-size:13px}details summary{cursor:pointer;font-weight:600}#history{max-height:260px;overflow:auto}@media(max-width:430px){.fields{grid-template-columns:1fr}h1{font-size:21px}#status{font-size:12px}}[hidden]{display:none!important}</style></head><body><main><header><div><h1>SmartRemote X</h1><small>Universal IR remote • Five appliances</small></div><span id="status">Connecting…</span></header>
<section class="card"><div class="grid" id="tabs"></div></section>
<section class="card"><p class="note">Tap any remote button to send IR. Custom = editable placeholder, not a verified appliance command.</p><div id="profileFields" class="fields"><div><label for="brand">Brand</label><select id="brand"></select></div><div><label for="model">IR model / profile</label><select id="model"></select></div><div class="wide" id="customField"><label for="exact">Exact appliance model (optional note)</label><input id="exact" maxlength="80" placeholder="Model number from appliance label"></div></div><p class="note" id="profileNote"></p></section>
<section class="card"><h2 id="heading">Remote</h2><div id="remote"></div><p id="message" role="status">Ready</p><pre id="signal">Last signal: none</pre><p class="note">D26 • ESP32 send completion, not optical or appliance confirmation.</p></section>
<section class="card"><h2>Hardware status</h2><p id="sensor" role="status">Checking obstacle sensor…</p><p class="note">Obstacle sensor • D27 • filtered digital output. Requires its own IR emitter.</p><p id="clients"></p><button id="cameraTest" disabled>Camera Test (12 NEC frames)</button><p class="note" id="cameraStatus" role="status">Point a second phone camera at the IR LED, then press Camera Test.</p></section><section class="card"><details open><summary>Command history</summary><ol id="history"></ol><button id="clear">Clear history</button></details></section></main>
<script>
const DEVICES = {"TV": [["POWER", "Power"], ["VOL_UP", "Volume +"], ["MUTE", "Mute"], ["CH_UP", "Channel +"], ["VOL_DOWN", "Volume −"], ["MENU", "Menu"], ["CH_DOWN", "Channel −"], ["UP", "▲"], ["LEFT", "◀"], ["OK", "OK"], ["RIGHT", "▶"], ["DOWN", "▼"], ["HOME", "Home"], ["BACK", "Back"], ["SOURCE", "Source"], ["INFO", "Info"], ["EXIT", "Exit"], ["NUM_0", "0"], ["NUM_1", "1"], ["NUM_2", "2"], ["NUM_3", "3"], ["NUM_4", "4"], ["NUM_5", "5"], ["NUM_6", "6"], ["NUM_7", "7"], ["NUM_8", "8"], ["NUM_9", "9"]], "AC": [["POWER", "Power"], ["COOL", "Cool"], ["HEAT", "Heat"], ["DRY", "Dry"], ["AUTO", "Auto"], ["FAN", "Fan"], ["SWING", "Swing"], ["FAN_LOW", "Low"], ["FAN_MED", "Medium"], ["FAN_HIGH", "High"], ["SLEEP", "Sleep"], ["TURBO", "Turbo"], ["TEMP_16", "16°C"], ["TEMP_17", "17°C"], ["TEMP_18", "18°C"], ["TEMP_19", "19°C"], ["TEMP_20", "20°C"], ["TEMP_21", "21°C"], ["TEMP_22", "22°C"], ["TEMP_23", "23°C"], ["TEMP_24", "24°C"], ["TEMP_25", "25°C"], ["TEMP_26", "26°C"], ["TEMP_27", "27°C"], ["TEMP_28", "28°C"], ["TEMP_29", "29°C"], ["TEMP_30", "30°C"]], "DTH": [["POWER", "Power"], ["VOL_UP", "Volume +"], ["MUTE", "Mute"], ["CH_UP", "Channel +"], ["VOL_DOWN", "Volume −"], ["MENU", "Menu"], ["CH_DOWN", "Channel −"], ["UP", "▲"], ["LEFT", "◀"], ["OK", "OK"], ["RIGHT", "▶"], ["DOWN", "▼"], ["HOME", "Home"], ["BACK", "Back"], ["SOURCE", "Source"], ["INFO", "Info"], ["EXIT", "Exit"], ["NUM_0", "0"], ["NUM_1", "1"], ["NUM_2", "2"], ["NUM_3", "3"], ["NUM_4", "4"], ["NUM_5", "5"], ["NUM_6", "6"], ["NUM_7", "7"], ["NUM_8", "8"], ["NUM_9", "9"]], "FAN": [["POWER", "Power"], ["SPEED_1", "Speed 1"], ["SPEED_2", "Speed 2"], ["SPEED_3", "Speed 3"], ["SPEED_4", "Speed 4"], ["SPEED_5", "Speed 5"], ["SPEED_6", "Speed 6"], ["SPEED_UP", "Speed +"], ["SPEED_DOWN", "Speed −"], ["SWING", "Swing"], ["BOOST", "Boost"], ["SLEEP", "Sleep"], ["TIMER", "Timer"]], "SOUND": [["POWER", "Power"], ["VOL_UP", "Volume +"], ["MUTE", "Mute"], ["VOL_DOWN", "Volume −"], ["BASS_UP", "Bass +"], ["BASS_DOWN", "Bass −"], ["TREBLE_UP", "Treble +"], ["TREBLE_DOWN", "Treble −"], ["SOURCE", "Source"], ["HDMI", "HDMI"], ["OPTICAL", "Optical"], ["BT_INPUT", "Bluetooth input"], ["MOVIE", "Movie"], ["MUSIC", "Music"], ["PLAY_PAUSE", "Play / pause"], ["PREV", "Previous"], ["NEXT", "Next"]]};
const ICONS={TV:'▣',AC:'❄',DTH:'▤',FAN:'✣',SOUND:'♫'};
const NAMES={TV:'TV',AC:'AC',DTH:'DTH',FAN:'Fan',SOUND:'Soundbar'};
let device='TV',temp=24,busy=false,online=false,polling=false,cameraRunning=false,profiles=[],enabled={},custom={};
const el=id=>document.getElementById(id);
let prefs={};try{prefs=JSON.parse(localStorage.getItem('srx-db-v2')||'{}')||{};}catch(e){};
function save(){try{localStorage.setItem('srx-db-v2',JSON.stringify(prefs));}catch(e){}}
function setting(){return prefs[device]||(prefs[device]={});}
function fill(select,items){select.replaceChildren();for(const [v,t] of items){const o=document.createElement('option');o.value=v;o.textContent=t;select.append(o);}}
function current(){return profiles.find(p=>p.id===el('model').value&&p.device===device);}
function needsExact(){const p=current();return !!p&&['TV','AC'].includes(device);}
function selectModels(){const p=setting();const choices=profiles.filter(x=>x.device===device&&x.brand===el('brand').value);fill(el('model'),choices.map(x=>[x.id,x.model]));if(choices.some(x=>x.id===p.profile))el('model').value=p.profile;p.brand=el('brand').value;p.profile=el('model').value;el('exact').value=(p.exact||{})[p.profile]||'';el('customField').hidden=!needsExact();save();render();}
function selectDevice(){const p=setting();const brands=[...new Set(profiles.filter(x=>x.device===device).map(x=>x.brand))];fill(el('brand'),brands.map(x=>[x,x]));if(brands.includes(p.brand))el('brand').value=p.brand;el('profileFields').hidden=false;selectModels();}
function keyFor(cmd){return cmd==='TEMP_UP'?'TEMP_'+Math.min(30,temp+1):cmd==='TEMP_DOWN'?'TEMP_'+Math.max(16,temp-1):cmd;}
function configured(cmd){return (enabled[el('model').value]||[]).includes(keyFor(cmd));}
function button(label,cmd,cls=''){const ok=configured(cmd);const tag=(custom[el('model').value]||[]).includes(keyFor(cmd))?'Custom code':ok?'IR code':'Unavailable';return `<button class="${cls} ${!ok?'missing':''}" data-command="${cmd}">${label}<small class="tag">${tag}</small></button>`;}
function group(items,cls='grid'){return `<div class="${cls}">${items.map(([cmd,label])=>button(label,cmd)).join('')}</div>`;}
function render(){el('heading').textContent=NAMES[device]+' Remote';document.querySelectorAll('[data-device]').forEach(b=>{b.classList.toggle('selected',b.dataset.device===device);b.setAttribute('aria-pressed',String(b.dataset.device===device));});const p=current();el('profileNote').textContent=p?`${p.brand} • ${p.model} • ${(enabled[p.id]||[]).length} mapped buttons`:'Loading profiles…';let html=button(device==='AC'&&p&&p.id==='ac_lg_6711'?'Power on':'Power','POWER','power');if(device==='AC'&&p&&p.id==='ac_lg_6711')html+=button('Power off','POWER_OFF');if(device==='AC'){html+=`<div class="temp">${temp}°C</div><p class="note" style="text-align:center">Requested setting; not measured temperature. LG state commands turn AC on.</p>`+group([['TEMP_DOWN','− Temp'],['TEMP_UP','+ Temp']],'grid two')+'<h2>Mode & swing</h2>'+group(DEVICES.AC.slice(1,7))+'<h2>Fan & comfort</h2>'+group(DEVICES.AC.slice(7,12));}else if(device==='TV'||device==='DTH'){html+=group(DEVICES[device].slice(1,7));html+='<div class="grid nav"><span></span>'+button('▲','UP')+'<span></span>'+button('◀','LEFT')+button('OK','OK')+button('▶','RIGHT')+'<span></span>'+button('▼','DOWN')+'<span></span></div>';html+=group(DEVICES[device].slice(12,15));html+='<h2>Number pad</h2>'+group([...DEVICES[device].filter(x=>/^NUM_[1-9]$/.test(x[0])),['INFO','Info'],['NUM_0','0'],['EXIT','Exit']]);}else{html+=group(DEVICES[device].slice(1));}el('remote').innerHTML=html;sync();}
function sync(){document.querySelectorAll('[data-command], [data-device], #brand, #model, #exact').forEach(b=>b.disabled=busy||((!online||cameraRunning)&&b.matches('[data-command]')));el('cameraTest').disabled=busy||!online||cameraRunning;}
async function request(url,options={}){const c=new AbortController(),t=setTimeout(()=>c.abort(),8000);try{const r=await fetch(url,{...options,signal:c.signal,cache:'no-store'});const j=await r.json();if(!r.ok)throw Error(j.message||'Request failed');return j;}finally{clearTimeout(t);}}
function log(s){const li=document.createElement('li');li.textContent=new Date().toLocaleTimeString()+' — '+s;el('history').prepend(li);while(el('history').children.length>20)el('history').lastChild.remove();}
async function send(cmd){if(busy||!online||cameraRunning)return;const d=device,p=current(),a=keyFor(cmd);if(!p)return;const isCustom=(custom[p.id]||[]).includes(a);if((cmd==='TEMP_UP'&&temp===30)||(cmd==='TEMP_DOWN'&&temp===16))return;busy=true;sync();el('message').textContent='Sending '+NAMES[d]+' / '+a+'…';el('signal').textContent='Waiting for ESP32…';try{const data=await request('/command',{method:'POST',body:new URLSearchParams({device:d,profile:p.id,action:a,model:el('exact').value.trim()})});if(d==='AC'&&a.startsWith('TEMP_'))temp=Number(a.slice(5));el('message').textContent=data.message;el('signal').textContent=data.signal;log(data.signal);}catch(e){el('message').textContent=e.message;el('signal').textContent='Send not confirmed: '+d+' / '+a;log('Send not confirmed: '+d+' / '+a+' — '+e.message);}finally{busy=false;render();}}
async function cameraTest(){if(busy||!online||cameraRunning)return;busy=true;sync();el('cameraStatus').textContent='Starting camera test…';try{const data=await request('/camera-test',{method:'POST'});cameraRunning=true;el('cameraStatus').textContent=data.message;log(data.signal);}catch(e){el('cameraStatus').textContent='Test not confirmed: '+e.message;}finally{busy=false;sync();poll();}}
async function poll(){if(polling||busy||!profiles.length)return;polling=true;try{const s=await request('/status');online=true;const wasRunning=cameraRunning;cameraRunning=s.cameraRemaining>0;if(cameraRunning){el('cameraStatus').textContent='Transmitting NEC 0x00 / 0x55 — '+(12-s.cameraRemaining)+'/12 frames sent';}else if(wasRunning||s.cameraDone){el('cameraStatus').textContent='Camera test complete — 12 send calls. Check the LED on your camera.';}el('status').textContent='● Connected';el('status').className='status';el('sensor').textContent=!s.ready?'Settling sensor…':s.detected?'● Object Detected':'● No Object Detected';el('sensor').className=!s.ready?'note':s.detected?'warning':'good';el('clients').textContent='Wi-Fi clients: '+s.clients+' • Send calls: '+s.count+' • D27 raw: '+s.raw; }catch(e){online=false;el('status').textContent='● Offline';el('status').className='offline';el('sensor').textContent='Sensor unavailable — ESP32 offline';el('sensor').className='offline';el('clients').textContent='';}finally{polling=false;sync();}}
async function boot(){try{const data=await request('/profiles');profiles=data.profiles;enabled=data.enabled;custom=data.custom||{};selectDevice();await poll();}catch(e){el('message').textContent='Profile loading failed. Retrying…';setTimeout(boot,2500);}}
el('tabs').innerHTML=Object.keys(DEVICES).map(d=>`<button data-device="${d}"><span>${ICONS[d]}</span>${NAMES[d]}</button>`).join('');
el('tabs').onclick=e=>{const b=e.target.closest('[data-device]');if(b&&!busy&&profiles.length){device=b.dataset.device;selectDevice();}};el('brand').onchange=selectModels;el('model').onchange=()=>{const p=setting();p.profile=el('model').value;el('exact').value=(p.exact||{})[p.profile]||'';el('customField').hidden=!needsExact();save();render();};el('exact').oninput=()=>{const p=setting();(p.exact||(p.exact={}))[p.profile]=el('exact').value;save();};el('remote').onclick=e=>{const b=e.target.closest('[data-command]');if(b)send(b.dataset.command);};el('cameraTest').onclick=cameraTest;el('clear').onclick=()=>el('history').replaceChildren();render();boot();setInterval(poll,1000);
</script></body></html>
)HTML";

unsigned long frameCount = 0;
// Camera test only: independent NEC frames for optical observation.
const uint8_t CAMERA_FRAMES = 12;
const uint16_t CAMERA_ADDRESS = 0x00;
const uint8_t CAMERA_COMMAND = 0x55;
uint8_t cameraRemaining = 0;
unsigned long nextCameraFrame = 0;
bool cameraDone = false;
// Editable LG full-state defaults. Source: IRremoteESP8266 ir_LG.h / ir_LG.cpp.
uint8_t lgTemp = 24, lgMode = 0, lgFan = 2;
uint32_t lgFrame(uint16_t address, uint16_t command) {
    uint8_t sum = 0;
    for (int i=0;i<4;i++) sum += (command >> (4*i)) & 15;
    return (uint32_t(address) << 20) | (uint32_t(command) << 4) | (sum & 15);
}
void sendLGFrame(uint32_t frame) {
    // LG original 28-bit, MSB first. Not LG2.
    uint16_t pulses[59]; pulses[0]=8500; pulses[1]=4250;
    for(int i=0;i<28;i++){pulses[2+i*2]=550;pulses[3+i*2]=(frame & (1UL<<(27-i)))?1600:550;}
    pulses[58]=550; IrSender.sendRaw(pulses,59,38);
}

const char* protocolName(int p) {
    switch(p) { case P_CUSTOM:return "CUSTOM NEC (unverified)"; case P_LG_FIXED:return "LG fixed 28-bit"; case P_NEC:return "NEC"; case P_SAMSUNG:return "Samsung"; case P_SONY:return "Sony 12-bit"; case P_RAW:return "RAW"; case P_RC5:return "RC5"; case P_LG_STATE:return "LG AC 28-bit"; }
    return "Unknown";
}
String quote(const String& s) {
    String r="\"";
    for (unsigned int i=0;i<s.length();i++) {
        char c=s[i]; if(c=='"'||c=='\\') r+='\\';
        if((unsigned char)c>=32) r+=c;
    }
    r+='"';return r;
}
void reply(int status,const String& message,const String& signal="") {
    server.send(status,"application/json",String("{\"message\":")+quote(message)+",\"signal\":"+quote(signal)+"}");
}
void handleProfiles() {
    String json; json.reserve(14000); json="{\"profiles\":[";
    bool first=true;
    for(const Profile& p:profiles) {
        if(!first)json+=',';first=false;
        json+=String("{\"device\":")+quote(p.device)+",\"brand\":"+quote(p.brand)+",\"model\":"+quote(p.model)+",\"id\":"+quote(p.id)+"}";
    }
    json+="],\"enabled\":{";first=true;
    for(const Profile& p:profiles) {
        if(!first)json+=',';first=false;json+=quote(p.id)+":[";bool f=true;
        for(const IRCode& c:codes)if(c.enabled&&strcmp(c.profile,p.id)==0){if(!f)json+=',';f=false;json+=quote(c.action);}
        json+=']';
    }
    json+="},\"custom\":{";first=true;
    for(const Profile& p:profiles){if(!first)json+=',';first=false;json+=quote(p.id)+":[";bool f=true;
        for(const IRCode& c:codes)if(c.enabled&&c.protocol==P_CUSTOM&&strcmp(c.profile,p.id)==0){if(!f)json+=',';f=false;json+=quote(c.action);}json+=']';}
    json+="}}";server.send(200,"application/json",json);
}
void handleCommand() {
    if(cameraRemaining){reply(409,"Camera test running; wait for completion");return;}
    String device=server.arg("device"), profile=server.arg("profile"), action=server.arg("action");
    const Profile* p=nullptr;
    for(const Profile& x:profiles)if(device==x.device&&profile==x.id){p=&x;break;}
    if(!p){reply(400,"Invalid appliance/profile");return;}

    for(const IRCode& c:codes)if(profile==c.profile&&action==c.action) {
        if(!c.enabled){reply(409,"No appliance code. Edit codes[] and upload again.");return;}

        uint32_t fullFrame=0;
        switch(c.protocol) {
            case P_CUSTOM: if(c.command>255){reply(409,"Invalid custom NEC command");return;} IrSender.sendNEC(c.address,c.command,CUSTOM_REPEATS);break;
            case P_LG_FIXED: fullFrame=lgFrame(c.address,c.command);sendLGFrame(fullFrame);break;
            case P_RC5: if(c.address>31||c.command>127){reply(409,"Invalid RC5 code");return;} IrSender.sendRC5(c.address,c.command,0);break;
            case P_LG_STATE: {
                if(action.startsWith("TEMP_")) lgTemp=c.command;
                else if(action.startsWith("FAN_")) lgFan=c.command;
                else if(action!="POWER" && action!="POWER_OFF") lgMode=c.command;
                uint16_t word = action=="POWER_OFF" ? c.command : ((uint16_t(lgMode)<<8) | (uint16_t(lgTemp-15)<<4) | lgFan);
                fullFrame=lgFrame(c.address,word);sendLGFrame(fullFrame);break;
            }
            case P_NEC: if(c.command>255){reply(409,"Invalid NEC command");return;} IrSender.sendNEC(c.address,c.command,NEC_REPEATS);break;
            case P_SAMSUNG: if(c.command>255){reply(409,"Invalid Samsung command");return;} IrSender.sendSamsung(c.address,c.command,0);break;
            case P_SONY: if(c.address>31||c.command>127){reply(409,"Invalid Sony code");return;} IrSender.sendSony(c.address,c.command,2,12);break;
            case P_RAW: {
                if(!c.raw||c.length<3||c.length>1200||c.khz<30||c.khz>60){reply(409,"Invalid RAW frame");return;}
                unsigned long total=0;for(unsigned int i=0;i<c.length;i++){if(!c.raw[i]){reply(409,"Zero RAW timing");return;}total+=c.raw[i];}
                if(total>500000){reply(409,"RAW frame too long");return;}
                IrSender.sendRaw(c.raw,c.length,c.khz);break;
            }
            default: reply(409,"Unknown IR protocol");return;
        }
        sensorResume=millis()+180; sensorReady=false; sensorChanged=millis();
        frameCount++;
        String signal=String("IR / ")+profile+" / "+action+" | "+protocolName(c.protocol);
        if(c.protocol==P_LG_STATE||c.protocol==P_LG_FIXED)signal+=String(" | frame 0x")+String(fullFrame,HEX);
        else if(c.protocol==P_RAW){signal+=String(" | ")+String(c.khz)+" kHz | timings (us): ";for(unsigned int i=0;i<c.length;i++){if(i)signal+=',';signal+=String(c.raw[i]);}}
        else signal+=String(" | address 0x")+String(c.address,HEX)+" command 0x"+String(c.command,HEX);
        if(c.protocol==P_CUSTOM)signal+=String(" | NEC repeats ")+String(CUSTOM_REPEATS);
        if(c.protocol==P_NEC)signal+=String(" | NEC repeats ")+String(NEC_REPEATS);
        if(c.protocol==P_SONY)signal+=" | 12 bits | 2 repeats";
        signal+=" | GPIO 26";
        Serial.println(signal);
        reply(200,c.protocol==P_CUSTOM?"IR send completed (editable placeholder)":"IR send completed (appliance response unverified)",signal);return;
    }
    reply(400,"Unknown command");
}
void handleCameraTest(){
    if(cameraRemaining){reply(409,"Camera test already running");return;}
    cameraRemaining=CAMERA_FRAMES; cameraDone=false; nextCameraFrame=millis();
    reply(200,"Camera test started — watch the IR LED", "CAMERA TEST / NEC | address 0x00 command 0x55 | 12 frames scheduled | GPIO 26");
}
void updateCameraTest(){
    if(!cameraRemaining || (int32_t)(millis()-nextCameraFrame)<0) return;
    IrSender.sendNEC(CAMERA_ADDRESS,CAMERA_COMMAND,0);
    frameCount++; cameraRemaining--;
    sensorResume=millis()+180; sensorReady=false; sensorChanged=millis();
    nextCameraFrame=millis()+130;
    if(!cameraRemaining){cameraDone=true;Serial.println("Camera test complete: 12 NEC frames sent on GPIO 26");}
}
void handleStatus(){String json=String("{\"sensor\":")+String(sensorStable)+",\"raw\":"+String(digitalRead(IR_SENSOR))+",\"ready\":"+(sensorReady?"true":"false")+",\"detected\":"+((SENSOR_ACTIVE_LOW?sensorStable==LOW:sensorStable==HIGH)?"true":"false")+",\"clients\":"+String(WiFi.softAPgetStationNum())+",\"count\":"+String(frameCount)+",\"cameraRemaining\":"+String(cameraRemaining)+",\"cameraDone\":"+(cameraDone?"true":"false")+"}";server.sendHeader("Cache-Control","no-store");server.send(200,"application/json",json);}
void setup(){Serial.begin(115200);pinMode(IR_SENSOR,INPUT_PULLUP);sensorRaw=sensorStable=digitalRead(IR_SENSOR);sensorChanged=millis();IrSender.begin();WiFi.mode(WIFI_AP);if(!WiFi.softAP(ssid,password)){Serial.println("Wi-Fi startup failed");return;}server.on("/",HTTP_GET,[](){server.sendHeader("Cache-Control","no-store");server.send_P(200,"text/html",page);});server.on("/profiles",HTTP_GET,handleProfiles);server.on("/status",HTTP_GET,handleStatus);server.on("/command",HTTP_POST,handleCommand);server.on("/camera-test",HTTP_POST,handleCameraTest);server.begin();Serial.println("SmartRemote X Simple IR Started");Serial.println(WiFi.softAPIP());}
void loop(){updateSensor();server.handleClient();updateCameraTest();delay(2);}
