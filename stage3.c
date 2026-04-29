#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct Record {
    int16_t  squirrel;
    int32_t  kiss;
    int16_t  voyage;
    uint8_t  swim;
    int16_t  ship;
    int64_t  fairies;
    float    volleyball;
    uint64_t thunder;
    char     instrument[8];
    double   frogs;
    uint32_t secretary;
    uint32_t roof;
    char     map;
    int8_t   tin;
    int16_t  comb;
    int16_t  act;
    float    noise;
};

static void write_record(FILE *fp, struct Record *r) {
    fwrite(&r->squirrel,   sizeof(r->squirrel),   1, fp);
    fwrite(&r->kiss,       sizeof(r->kiss),       1, fp);
    fwrite(&r->voyage,     sizeof(r->voyage),     1, fp);
    fwrite(&r->swim,       sizeof(r->swim),       1, fp);
    fwrite(&r->ship,       sizeof(r->ship),       1, fp);
    fwrite(&r->fairies,    sizeof(r->fairies),    1, fp);
    fwrite(&r->volleyball, sizeof(r->volleyball), 1, fp);
    fwrite(&r->thunder,    sizeof(r->thunder),    1, fp);
    fwrite(r->instrument,  sizeof(char),          8, fp);
    fwrite(&r->frogs,      sizeof(r->frogs),      1, fp);
    fwrite(&r->secretary,  sizeof(r->secretary),  1, fp);
    fwrite(&r->roof,       sizeof(r->roof),       1, fp);
    fwrite(&r->map,        sizeof(r->map),        1, fp);
    fwrite(&r->tin,        sizeof(r->tin),        1, fp);
    fwrite(&r->comb,       sizeof(r->comb),       1, fp);
    fwrite(&r->act,        sizeof(r->act),        1, fp);
    fwrite(&r->noise,      sizeof(r->noise),      1, fp);
}

static void read_record(FILE *fp, struct Record *r) {
    fread(&r->squirrel,   sizeof(r->squirrel),   1, fp);
    fread(&r->kiss,       sizeof(r->kiss),       1, fp);
    fread(&r->voyage,     sizeof(r->voyage),     1, fp);
    fread(&r->swim,       sizeof(r->swim),       1, fp);
    fread(&r->ship,       sizeof(r->ship),       1, fp);
    fread(&r->fairies,    sizeof(r->fairies),    1, fp);
    fread(&r->volleyball, sizeof(r->volleyball), 1, fp);
    fread(&r->thunder,    sizeof(r->thunder),    1, fp);
    fread(r->instrument,  sizeof(char),          8, fp);
    fread(&r->frogs,      sizeof(r->frogs),      1, fp);
    fread(&r->secretary,  sizeof(r->secretary),  1, fp);
    fread(&r->roof,       sizeof(r->roof),       1, fp);
    fread(&r->map,        sizeof(r->map),        1, fp);
    fread(&r->tin,        sizeof(r->tin),        1, fp);
    fread(&r->comb,       sizeof(r->comb),       1, fp);
    fread(&r->act,        sizeof(r->act),        1, fp);
    fread(&r->noise,      sizeof(r->noise),      1, fp);
}

static int compare(const void *a, const void *b) {
    struct Record *r1 = *(struct Record **)a;
    struct Record *r2 = *(struct Record **)b;

    if (r1->tin != r2->tin)
        return (r1->tin > r2->tin) ? -1 : 1;

    int cmp = strncmp(r1->instrument, r2->instrument, 8);
    if (cmp != 0) return cmp;

    if (r1->squirrel != r2->squirrel)
        return (r1->squirrel < r2->squirrel) ? -1 : 1;
    if (r1->frogs != r2->frogs)
        return (r1->frogs < r2->frogs) ? -1 : 1;
    if (r1->act != r2->act)
        return (r1->act > r2->act) ? -1 : 1;
    if (r1->voyage != r2->voyage)
        return (r1->voyage > r2->voyage) ? -1 : 1;
    if (r1->kiss != r2->kiss)
        return (r1->kiss > r2->kiss) ? -1 : 1;
    if (r1->noise != r2->noise)
        return (r1->noise > r2->noise) ? -1 : 1;
    if (r1->roof != r2->roof)
        return (r1->roof < r2->roof) ? -1 : 1;
    if (r1->volleyball != r2->volleyball)
        return (r1->volleyball < r2->volleyball) ? -1 : 1;
    if (r1->ship != r2->ship)
        return (r1->ship < r2->ship) ? -1 : 1;
    if (r1->fairies != r2->fairies)
        return (r1->fairies < r2->fairies) ? -1 : 1;
    if (r1->comb != r2->comb)
        return (r1->comb < r2->comb) ? -1 : 1;
    if (r1->secretary != r2->secretary)
        return (r1->secretary > r2->secretary) ? -1 : 1;
    if (r1->thunder != r2->thunder)
        return (r1->thunder > r2->thunder) ? -1 : 1;
    if (r1->swim != r2->swim)
        return (r1->swim < r2->swim) ? -1 : 1;
    if (r1->map != r2->map)
        return (r1->map < r2->map) ? -1 : 1;

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s inputfile outputfile\n", argv[0]);
        return 1;
    }

    FILE *fp_in = fopen(argv[1], "rb");
    if (fp_in == NULL) {
        fprintf(stderr, "Error: cannot open file %s\n", argv[1]);
        return 1;
    }

    FILE *fp_out = fopen(argv[2], "wb");
    if (fp_out == NULL) {
        fprintf(stderr, "Error: cannot open file %s\n", argv[2]);
        fclose(fp_in);
        return 1;
    }

    int capacity = 10;
    int count = 0;
    struct Record *records = malloc(capacity * sizeof(struct Record));

    struct Record temp;
    while (fread(&temp.squirrel, sizeof(temp.squirrel), 1, fp_in) == 1) {
        fread(&temp.kiss,       sizeof(temp.kiss),       1, fp_in);
        fread(&temp.voyage,     sizeof(temp.voyage),     1, fp_in);
        fread(&temp.swim,       sizeof(temp.swim),       1, fp_in);
        fread(&temp.ship,       sizeof(temp.ship),       1, fp_in);
        fread(&temp.fairies,    sizeof(temp.fairies),    1, fp_in);
        fread(&temp.volleyball, sizeof(temp.volleyball), 1, fp_in);
        fread(&temp.thunder,    sizeof(temp.thunder),    1, fp_in);
        fread(temp.instrument,  sizeof(char),            8, fp_in);
        fread(&temp.frogs,      sizeof(temp.frogs),      1, fp_in);
        fread(&temp.secretary,  sizeof(temp.secretary),  1, fp_in);
        fread(&temp.roof,       sizeof(temp.roof),       1, fp_in);
        fread(&temp.map,        sizeof(temp.map),        1, fp_in);
        fread(&temp.tin,        sizeof(temp.tin),        1, fp_in);
        fread(&temp.comb,       sizeof(temp.comb),       1, fp_in);
        fread(&temp.act,        sizeof(temp.act),        1, fp_in);
        fread(&temp.noise,      sizeof(temp.noise),      1, fp_in);

        if (count >= capacity) {
            capacity *= 2;
            records = realloc(records, capacity * sizeof(struct Record));
        }
        records[count++] = temp;
    }
    fclose(fp_in);

    struct Record **ptrs = malloc(count * sizeof(struct Record *));
    for (int i = 0; i < count; i++) {
        ptrs[i] = &records[i];
    }

    qsort(ptrs, count, sizeof(struct Record *), compare);

    for (int i = 0; i < count; i++) {
        write_record(fp_out, ptrs[i]);
    }

    free(ptrs);
    free(records);
    fclose(fp_out);
    return 0;
}