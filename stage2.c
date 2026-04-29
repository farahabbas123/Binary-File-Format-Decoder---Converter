#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>

struct Record {
    int16_t  squirrel;
    int32_t  kiss;          // signed
    int16_t  voyage;
    uint8_t  swim;
    int16_t  ship;
    int64_t  fairies;
    float    volleyball;
    uint64_t thunder;
    char     instrument[8]; // EXACTLY 8 bytes
    double   frogs;
    uint32_t secretary;
    uint32_t roof;
    char     map;
    int8_t   tin;
    int16_t  comb;
    int16_t  act;
    float    noise;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (!fp) {
        fprintf(stderr, "Error: cannot open file '%s'\n", argv[1]);
        return 1;
    }

    printf("squirrel, kiss, voyage, swim, ship, fairies, volleyball, thunder, instrument, frogs, secretary, roof, map, tin, comb, act, noise\n");

    struct Record rec;

    while (fread(&rec.squirrel, sizeof(rec.squirrel), 1, fp) == 1) {
        fread(&rec.kiss,       sizeof(rec.kiss),       1, fp);
        fread(&rec.voyage,     sizeof(rec.voyage),     1, fp);
        fread(&rec.swim,       sizeof(rec.swim),       1, fp);
        fread(&rec.ship,       sizeof(rec.ship),       1, fp);
        fread(&rec.fairies,    sizeof(rec.fairies),    1, fp);
        fread(&rec.volleyball, sizeof(rec.volleyball), 1, fp);
        fread(&rec.thunder,    sizeof(rec.thunder),    1, fp);
        fread(rec.instrument,  8,                      1, fp);

        // safe string conversion
        char instrument_str[9];
        memcpy(instrument_str, rec.instrument, 8);
        instrument_str[8] = '\0';

        fread(&rec.frogs,     sizeof(rec.frogs),     1, fp);
        fread(&rec.secretary, sizeof(rec.secretary), 1, fp);
        fread(&rec.roof,      sizeof(rec.roof),      1, fp);
        fread(&rec.map,       sizeof(rec.map),       1, fp);
        fread(&rec.tin,       sizeof(rec.tin),       1, fp);
        fread(&rec.comb,      sizeof(rec.comb),      1, fp);
        fread(&rec.act,       sizeof(rec.act),       1, fp);
        fread(&rec.noise,     sizeof(rec.noise),     1, fp);

        printf("%d, %x, %d, %d, %d, %" PRId64 ", %.6f, %" PRIu64 ", %s, %.6f, %u, %u, %c, %d, %d, %d, %.6f\n",
            rec.squirrel,
            (unsigned int)rec.kiss,
            rec.voyage,
            rec.swim,
            rec.ship,
            rec.fairies,
            rec.volleyball,
            rec.thunder,
            instrument_str,
            rec.frogs,
            rec.secretary,
            rec.roof,
            rec.map,
            rec.tin,
            rec.comb,
            rec.act,
            rec.noise
        );
    }

    fclose(fp);
    return 0;
}