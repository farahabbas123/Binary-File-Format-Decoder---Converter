#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

struct Record {
    short squirrel;         // octal
    int kiss;
    short voyage;
    bool swim;
    short ship;
    int64_t fairies;
    float volleyball;
    uint64_t thunder;
    char instrument[8];
    double frogs;
    unsigned int secretary; // hex
    unsigned int roof;      // hex
    char map;
    char tin;               // octal
    short comb;
    short act;
    float noise;
};

int main() {

    struct Record myRecord = {
        0247, -268, 1, 0, 0, -7232594, 0.007461, 21025564,
        "show", 131.590868, 0x2B7, 0xE2E, 'a', 037, 1, 1, 0.032227
    };

    printf("squirrel, kiss, voyage, swim, ship, fairies, volleyball, thunder, instrument, frogs, secretary, roof, map, tin, comb, act, noise\n");
    printf("%d, %x, %d, %d, %d, %lld, %f, %llu, %s, %lf, %d, %d, %c, %d, %d, %d, %f\n",
        myRecord.squirrel,
        myRecord.kiss,
        myRecord.voyage,
        myRecord.swim,
        myRecord.ship,
        myRecord.fairies,
        myRecord.volleyball,
        myRecord.thunder,
        myRecord.instrument,
        myRecord.frogs,
        myRecord.secretary,
        myRecord.roof,
        myRecord.map,
        myRecord.tin,
        myRecord.comb,
        myRecord.act,
        myRecord.noise
    );

    return 0;
}