#include "GameHeaders.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <limits.h>
#include <errno.h>
#include <math.h>

#ifdef _WIN32
#include <direct.h>
#define make_dir(p) _mkdir(p)
#else
#include <sys/stat.h>
#include <sys/types.h>
#define make_dir(p) mkdir((p), 0755)
#endif


#define SAVE_BUF_SIZE 16384
#define MAX_FIELDS    40
#define SAVE_PATH_LEN 64

// ----------------------------- field tables -------------------------------

typedef enum { FieldInt, FieldFloat, FieldStr } FieldKind;

typedef struct
{
    const char *key;
    size_t      offset;
    FieldKind   kind;
    size_t      size; // strings only
} FieldDef;

#define F_INT(T, m)   { #m, offsetof(T, m), FieldInt,   0 }
#define F_FLOAT(T, m) { #m, offsetof(T, m), FieldFloat, 0 }
#define F_STR(T, m)   { #m, offsetof(T, m), FieldStr,   sizeof(((T *)0)->m) }

typedef struct { int rain_chance; } GameExtra;

static const FieldDef racer_fields[] =
{
    F_STR(Racer, name),
    F_INT(Racer, is_trainee_named),
    F_INT(Racer, current_energy), F_INT(Racer, max_energy), F_INT(Racer, mood),
    F_INT(Racer, speed), F_INT(Racer, stamina), F_INT(Racer, power),
    F_INT(Racer, guts),  F_INT(Racer, wit),
    F_FLOAT(Racer, speed_multiplier), F_FLOAT(Racer, stamina_multiplier),
    F_FLOAT(Racer, power_multiplier), F_FLOAT(Racer, guts_multiplier),
    F_FLOAT(Racer, wit_multiplier),
    F_INT(Racer, frontrunner_affinity), F_INT(Racer, pacechaser_affinity),
    F_INT(Racer, latesurger_affinity),  F_INT(Racer, endcloser_affinity),
    F_INT(Racer, dirt_affinity),  F_INT(Racer, turf_affinity),
    F_INT(Racer, sprint_affinity), F_INT(Racer, mile_affinity),
    F_INT(Racer, medium_affinity), F_INT(Racer, long_affinity),
    F_INT(Racer, fans),
    F_INT(Racer, has_night_owl), F_INT(Racer, has_slacker),
    F_INT(Racer, has_slow_metabolism), F_INT(Racer, has_migraine),
    F_INT(Racer, has_dry_skin), F_INT(Racer, has_practice_poor),
};

static const FieldDef trainer_fields[] =
{
    F_STR(Trainer, name),
    F_INT(Trainer, is_trainer_named),
    F_INT(Trainer, cash), F_INT(Trainer, debt),
    F_INT(Trainer, debt_limit), F_INT(Trainer, credit_score),
    F_INT(Trainer, raceslotid),
};

// Only the turn is stored; biweek/month/season/year and their strings are derived.
static const FieldDef date_fields[] = { F_INT(Date, turn) };

static const FieldDef extra_fields[] = { F_INT(GameExtra, rain_chance) };

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

// Everything that gets saved, in one small struct (no pointers).
typedef struct
{
    Racer         trainee;
    Trainer       trainer;
    Date          date;
    GameExtra     extra;
    int           track_id[MAX_TRACKS];
    int           track_entered[MAX_TRACKS];
    unsigned char track_seen[MAX_TRACKS]; // bit0 = id seen, bit1 = entered seen
} SaveBlob;

typedef struct
{
    unsigned char racer[MAX_FIELDS];
    unsigned char trainer[MAX_FIELDS];
    unsigned char date[MAX_FIELDS];
    unsigned char extra[MAX_FIELDS];
} SeenFlags;

// ------------------------------ small helpers -----------------------------

typedef struct { char *data; size_t len; size_t cap; int overflow; } Buf;

static void buf_printf(Buf *b, const char *fmt, ...)
{
    if (b->overflow) return;
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(b->data + b->len, b->cap - b->len, fmt, ap);
    va_end(ap);
    if (n < 0 || (size_t)n >= b->cap - b->len) { b->overflow = 1; return; }
    b->len += (size_t)n;
}

static uint32_t fnv1a(const char *d, size_t n)
{
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < n; i++) { h ^= (unsigned char)d[i]; h *= 16777619u; }
    return h;
}

static int parse_int(const char *s, int *out)
{
    char *end;
    errno = 0;
    long v = strtol(s, &end, 10);
    if (end == s || *end != '\0' || errno == ERANGE || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

static int parse_float(const char *s, float *out)
{
    char *end;
    errno = 0;
    double v = strtod(s, &end);
    if (end == s || *end != '\0' || errno == ERANGE || !isfinite(v) || fabs(v) > 1e6) return 0;
    *out = (float)v;
    return 1;
}

static int file_exists(const char *path)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) return 0;
    fclose(fp);
    return 1;
}

static int slot_valid(int slot) { return slot >= SAVE_SLOT_AUTO && slot <= SAVE_SLOT_COUNT; }

static void slot_path(char *out, size_t n, int slot, const char *suffix)
{
    snprintf(out, n, SAVE_DIR "/save.%d.sav%s", slot, suffix);
}

// ------------------------------- writing ----------------------------------

static void write_fields(Buf *b, const char *prefix, const void *base,
                         const FieldDef *defs, size_t n)
{
    for (size_t i = 0; i < n; i++)
    {
        const char *p = (const char *)base + defs[i].offset;
        switch (defs[i].kind)
        {
            case FieldInt:
            {
                int v; memcpy(&v, p, sizeof v);
                buf_printf(b, "%s.%s=%d\n", prefix, defs[i].key, v);
                break;
            }
            case FieldFloat:
            {
                float v; memcpy(&v, p, sizeof v);
                buf_printf(b, "%s.%s=%.6f\n", prefix, defs[i].key, (double)v);
                break;
            }
            case FieldStr:
            {
                char tmp[NAMESIZE];
                size_t sz = defs[i].size < sizeof tmp ? defs[i].size : sizeof tmp;
                strncpy(tmp, p, sz - 1);
                tmp[sz - 1] = '\0';
                for (char *c = tmp; *c; c++) if (*c == '\n' || *c == '\r') *c = ' ';
                buf_printf(b, "%s.%s=%s\n", prefix, defs[i].key, tmp);
                break;
            }
        }
    }
}

static void blob_from_game(SaveBlob *b, const GameData *gd)
{
    memset(b, 0, sizeof *b);
    b->trainee = gd->trainee;
    b->trainer = gd->trainer;
    b->date    = gd->date;
    b->extra.rain_chance = gd->rain_chance;
    for (int i = 0; i < MAX_TRACKS; i++)
    {
        if (gd->trackmetadata[i].id == 0) continue; // empty / unloaded track
        b->track_id[i]      = gd->trackmetadata[i].id;
        b->track_entered[i] = gd->trackmetadata[i].entered;
        b->track_seen[i]    = 3;
    }
}

// Returns NULL if fine, otherwise a message saying what is out of range.
static const char *validate_blob(const SaveBlob *b)
{
    const Racer *r = &b->trainee;
    const Trainer *t = &b->trainer;

    if (r->max_energy < 1 || r->max_energy > MAX_ENERGY)          return "trainee.max_energy";
    if (r->current_energy < 0 || r->current_energy > r->max_energy) return "trainee.current_energy";
    if (r->mood < 0 || r->mood > 7)                               return "trainee.mood";
    if (r->speed   < 0 || r->speed   > 1200) return "trainee.speed";
    if (r->stamina < 0 || r->stamina > 1200) return "trainee.stamina";
    if (r->power   < 0 || r->power   > 1200) return "trainee.power";
    if (r->guts    < 0 || r->guts    > 1200) return "trainee.guts";
    if (r->wit     < 0 || r->wit     > 1200) return "trainee.wit";

    const float mults[5] = { r->speed_multiplier, r->stamina_multiplier, r->power_multiplier,
                             r->guts_multiplier, r->wit_multiplier };
    for (int i = 0; i < 5; i++)
        if (mults[i] < 0.0f || mults[i] > (float)MAX_MULT) return "trainee multiplier";

    const int affs[10] = { r->frontrunner_affinity, r->pacechaser_affinity, r->latesurger_affinity,
                           r->endcloser_affinity, r->dirt_affinity, r->turf_affinity,
                           r->sprint_affinity, r->mile_affinity, r->medium_affinity, r->long_affinity };
    for (int i = 0; i < 10; i++)
        if (affs[i] < 1 || affs[i] > 7) return "trainee affinity";

    if (r->fans < 0 || r->fans > 999999999) return "trainee.fans";

    const int flags[7] = { r->is_trainee_named, r->has_night_owl, r->has_slacker, r->has_slow_metabolism,
                           r->has_migraine, r->has_dry_skin, r->has_practice_poor };
    for (int i = 0; i < 7; i++)
        if (flags[i] < 0 || flags[i] > 1) return "trainee flag";

    if (t->is_trainer_named < 0 || t->is_trainer_named > 1) return "trainer.is_trainer_named";
    if (t->cash < 0 || t->cash > 100000)               return "trainer.cash";
    if (t->debt < 0 || t->debt > 100000)               return "trainer.debt";
    if (t->debt_limit < 0 || t->debt_limit > 100000)   return "trainer.debt_limit";
    if (t->credit_score < 0 || t->credit_score > 100000) return "trainer.credit_score";
    if (t->raceslotid < UNSET || t->raceslotid >= RACES_PER_TURN) return "trainer.raceslotid";

    if (b->date.turn < 1 || b->date.turn > GAMELENGTH) return "date.turn";
    if (b->extra.rain_chance < 0 || b->extra.rain_chance > 100) return "game.rain_chance";

    for (int i = 0; i < MAX_TRACKS; i++)
        if (b->track_seen[i] == 3 && (b->track_entered[i] < 0 || b->track_entered[i] > 15))
            return "track.entered";

    return NULL;
}

static int write_file_atomic(const char *path, const char *data, size_t len)
{
    char tmp[SAVE_PATH_LEN], bak[SAVE_PATH_LEN];
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    snprintf(bak, sizeof bak, "%s.bak", path);

    FILE *fp = fopen(tmp, "wb");
    if (!fp) return SAVE_ERR_IO;
    int ok = (fwrite(data, 1, len, fp) == len);
    if (fflush(fp) != 0) ok = 0;
    if (fclose(fp) != 0) ok = 0;
    if (!ok) { remove(tmp); return SAVE_ERR_IO; }

    // Keep the previous good save as .bak, then move the new one into place.
    int had_old = file_exists(path);
    if (had_old)
    {
        remove(bak); // rename() onto an existing file fails on Windows
        if (rename(path, bak) != 0) { remove(tmp); return SAVE_ERR_IO; }
    }
    if (rename(tmp, path) != 0)
    {
        if (had_old) rename(bak, path); // put the old save back
        remove(tmp);
        return SAVE_ERR_IO;
    }
    return SAVE_OK;
}

int save_game(const GameData *gamedata, int slot)
{
    if (!gamedata || !slot_valid(slot)) return SAVE_ERR_ARGS;

    SaveBlob blob;
    blob_from_game(&blob, gamedata);
    const char *bad = validate_blob(&blob);
    if (bad)
    {
        if (DEBUG_MODE) printf("Save refused: %s is out of range.\n", bad);
        return SAVE_ERR_ARGS; // never write a file we could not load back
    }

    if (make_dir(SAVE_DIR) != 0 && errno != EEXIST) return SAVE_ERR_IO;

    char text[SAVE_BUF_SIZE];
    Buf b = { text, 0, sizeof text, 0 };

    buf_printf(&b, "RMSAVE %d\n", SAVE_FORMAT_VERSION);
    buf_printf(&b, "meta.game_version=%s\n", GAME_VERSION);
    write_fields(&b, "trainee", &blob.trainee, racer_fields,   COUNT(racer_fields));
    write_fields(&b, "trainer", &blob.trainer, trainer_fields, COUNT(trainer_fields));
    write_fields(&b, "date",    &blob.date,    date_fields,    COUNT(date_fields));
    write_fields(&b, "game",    &blob.extra,   extra_fields,   COUNT(extra_fields));
    for (int i = 0; i < MAX_TRACKS; i++)
    {
        if (blob.track_seen[i] != 3) continue;
        buf_printf(&b, "track.%d.id=%d\n", i, blob.track_id[i]);
        buf_printf(&b, "track.%d.entered=%d\n", i, blob.track_entered[i]);
    }
    uint32_t h = fnv1a(b.data, b.len);        // covers everything above
    buf_printf(&b, "checksum=%08lx\n", (unsigned long)h);
    if (b.overflow) return SAVE_ERR_IO;

    char path[SAVE_PATH_LEN];
    slot_path(path, sizeof path, slot, "");
    return write_file_atomic(path, b.data, b.len);
}

// ------------------------------- reading ----------------------------------

// 1 = known key applied, 0 = unknown key (ignored), -1 = known key, bad value
static int apply_field(void *base, const FieldDef *defs, size_t n, unsigned char *seen,
                       const char *key, const char *val)
{
    if (n > MAX_FIELDS) return -1;
    for (size_t i = 0; i < n; i++)
    {
        if (strcmp(defs[i].key, key) != 0) continue;
        char *p = (char *)base + defs[i].offset;
        switch (defs[i].kind)
        {
            case FieldInt:   { int v;   if (!parse_int(val, &v))   return -1; memcpy(p, &v, sizeof v); break; }
            case FieldFloat: { float v; if (!parse_float(val, &v)) return -1; memcpy(p, &v, sizeof v); break; }
            case FieldStr:   { strncpy(p, val, defs[i].size - 1); p[defs[i].size - 1] = '\0'; break; }
        }
        seen[i] = 1;
        return 1;
    }
    return 0;
}

// 0 = ok, -1 = corrupt
static int parse_line(SaveBlob *blob, SeenFlags *seen, char *line)
{
    char *eq = strchr(line, '=');
    if (!eq) return 0;           // header / blank line
    *eq = '\0';
    const char *key = line, *val = eq + 1;
    int r = 0;

    if      (strncmp(key, "trainee.", 8) == 0) r = apply_field(&blob->trainee, racer_fields,   COUNT(racer_fields),   seen->racer,   key + 8, val);
    else if (strncmp(key, "trainer.", 8) == 0) r = apply_field(&blob->trainer, trainer_fields, COUNT(trainer_fields), seen->trainer, key + 8, val);
    else if (strncmp(key, "date.",    5) == 0) r = apply_field(&blob->date,    date_fields,    COUNT(date_fields),    seen->date,    key + 5, val);
    else if (strncmp(key, "game.",    5) == 0) r = apply_field(&blob->extra,   extra_fields,   COUNT(extra_fields),   seen->extra,   key + 5, val);
    else if (strncmp(key, "track.",   6) == 0)
    {
        char *dot;
        long idx = strtol(key + 6, &dot, 10);
        if (dot == key + 6 || *dot != '.' || idx < 0 || idx >= MAX_TRACKS) return -1;
        int v;
        if (!parse_int(val, &v)) return -1;
        if      (strcmp(dot + 1, "id") == 0)      { blob->track_id[idx] = v;      blob->track_seen[idx] |= 1; }
        else if (strcmp(dot + 1, "entered") == 0) { blob->track_entered[idx] = v; blob->track_seen[idx] |= 2; }
    }
    return r < 0 ? -1 : 0;
}

static int all_seen(const unsigned char *seen, size_t n)
{
    for (size_t i = 0; i < n; i++) if (!seen[i]) return 0;
    return 1;
}

static int read_blob_file(const char *path, SaveBlob *blob)
{
    memset(blob, 0, sizeof *blob);

    FILE *fp = fopen(path, "rb");
    if (!fp) return SAVE_ERR_MISSING;

    char buf[SAVE_BUF_SIZE];
    size_t len = fread(buf, 1, sizeof buf - 1, fp);
    int too_big = (len == sizeof buf - 1 && fgetc(fp) != EOF);
    int io_err = ferror(fp);
    fclose(fp);
    if (io_err) return SAVE_ERR_IO;
    if (too_big || len == 0) return SAVE_ERR_CORRUPT;
    buf[len] = '\0';
    if (strlen(buf) != len) return SAVE_ERR_CORRUPT; // embedded NUL

    // Header and version first, so a future format can change the checksum rules.
    if (strncmp(buf, "RMSAVE ", 7) != 0) return SAVE_ERR_CORRUPT;
    char *end;
    long ver = strtol(buf + 7, &end, 10);
    if (end == buf + 7 || ver < 1) return SAVE_ERR_CORRUPT;
    if (ver > SAVE_FORMAT_VERSION) return SAVE_ERR_VERSION;

    // Checksum line must be the last line
    char *p = NULL, *s = buf;
    while ((s = strstr(s, "\nchecksum=")) != NULL) { p = s; s++; }
    if (!p) return SAVE_ERR_CORRUPT;
    size_t covered = (size_t)(p - buf) + 1;
    char *hex_end;
    unsigned long stored = strtoul(p + 10, &hex_end, 16);
    if (hex_end == p + 10 || stored > 0xFFFFFFFFul) return SAVE_ERR_CORRUPT;
    if ((uint32_t)stored != fnv1a(buf, covered)) return SAVE_ERR_CORRUPT;
    buf[covered] = '\0'; // parse only the covered part

    SeenFlags seen;
    memset(&seen, 0, sizeof seen);
    char *cur = buf;
    while (*cur)
    {
        char *nl = strchr(cur, '\n');
        char *next = nl ? nl + 1 : cur + strlen(cur);
        if (nl) *nl = '\0';
        size_t l = strlen(cur);
        if (l > 0 && cur[l - 1] == '\r') cur[l - 1] = '\0';
        if (parse_line(blob, &seen, cur) != 0) return SAVE_ERR_CORRUPT;
        cur = next;
    }

    if (!all_seen(seen.racer,   COUNT(racer_fields))   ||
        !all_seen(seen.trainer, COUNT(trainer_fields)) ||
        !all_seen(seen.date,    COUNT(date_fields))    ||
        !all_seen(seen.extra,   COUNT(extra_fields)))
        return SAVE_ERR_CORRUPT;

    for (int i = 0; i < MAX_TRACKS; i++)
        if (blob->track_seen[i] != 0 && blob->track_seen[i] != 3) return SAVE_ERR_CORRUPT;

    if (validate_blob(blob) != NULL) return SAVE_ERR_CORRUPT;

    set_date_from_turn(&blob->date, blob->date.turn); // rebuild biweek/month/season/year + strings
    return SAVE_OK;
}

// Tries the slot file, then its .bak if the main file is missing or damaged.
static int read_blob(int slot, SaveBlob *blob)
{
    char path[SAVE_PATH_LEN], bak[SAVE_PATH_LEN];
    slot_path(path, sizeof path, slot, "");
    slot_path(bak,  sizeof bak,  slot, ".bak");

    int rc = read_blob_file(path, blob);
    if (rc == SAVE_OK || rc == SAVE_ERR_VERSION) return rc;
    if (read_blob_file(bak, blob) == SAVE_OK) return SAVE_OK;
    return rc;
}

static void apply_blob(GameData *gd, const SaveBlob *b)
{
    gd->trainee    = b->trainee;
    gd->trainer    = b->trainer;
    gd->date       = b->date;
    gd->rain_chance = b->extra.rain_chance;
    for (int i = 0; i < MAX_TRACKS; i++)
    {
        // Only restore entry state if this slot still holds the same race
        if (b->track_seen[i] == 3 && gd->trackmetadata[i].id == b->track_id[i])
            gd->trackmetadata[i].entered = b->track_entered[i];
    }
}

int load_game(GameData *gamedata, int slot)
{
    if (!gamedata || !slot_valid(slot)) return SAVE_ERR_ARGS;

    SaveBlob blob;
    int rc = read_blob(slot, &blob);
    if (rc != SAVE_OK) return rc;           // gamedata untouched

    initialize_game(gamedata);              // rebuilds track data and the sorted_* pointers
    apply_blob(gamedata, &blob);
    return SAVE_OK;
}

int get_save_summary(int slot, SaveSummary *out)
{
    if (!out) return SAVE_ERR_ARGS;
    memset(out, 0, sizeof *out);
    if (!slot_valid(slot)) return SAVE_ERR_ARGS;

    char path[SAVE_PATH_LEN], bak[SAVE_PATH_LEN];
    slot_path(path, sizeof path, slot, "");
    slot_path(bak,  sizeof bak,  slot, ".bak");
    out->exists = file_exists(path) || file_exists(bak);

    SaveBlob blob;
    int rc = read_blob(slot, &blob);
    if (rc != SAVE_OK) return rc;

    out->valid = 1;
    out->date = blob.date;
    strncpy(out->trainee_name, blob.trainee.name, NAMESIZE - 1);
    strncpy(out->trainer_name, blob.trainer.name, NAMESIZE - 1);
    out->cash = blob.trainer.cash;
    out->fans = blob.trainee.fans;
    return SAVE_OK;
}

int delete_save(int slot)
{
    if (!slot_valid(slot)) return SAVE_ERR_ARGS;
    char path[SAVE_PATH_LEN], bak[SAVE_PATH_LEN], tmp[SAVE_PATH_LEN];
    slot_path(path, sizeof path, slot, "");
    slot_path(bak,  sizeof bak,  slot, ".bak");
    slot_path(tmp,  sizeof tmp,  slot, ".tmp");
    remove(bak);
    remove(tmp);
    remove(path);
    return file_exists(path) ? SAVE_ERR_IO : SAVE_OK;
}

const char *save_error_text(int code)
{
    switch (code)
    {
        case SAVE_OK:          return "OK";
        case SAVE_ERR_ARGS:    return "Invalid slot or invalid game data.";
        case SAVE_ERR_IO:      return "Could not write to the saves folder.";
        case SAVE_ERR_MISSING: return "No save found in that slot.";
        case SAVE_ERR_CORRUPT: return "Save file is damaged.";
        case SAVE_ERR_VERSION: return "Save was made by a newer version of the game.";
        default:               return "Unknown save error.";
    }
}
