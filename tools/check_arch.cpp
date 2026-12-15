// The check harness of mesure.py : what a variant computes, not how fast. The same program state
// as the timing harness (libraries/arch/cpu_arch.cpp) : the sample rate FLASH_SR (48000), every
// widget at its declared default, the buttons and checkboxes pressed (FLASH_PRESS=1), the
// soundfiles loaded, LCG noise on every input ; but a fresh instance, a new block of noise for
// every block of 512 frames, and no timing.
//
//   <exe> <file>   computes CHECK_SAMPLES frames (48000 by default) and writes them to <file> :
//                  every output in turn, its frames as little-endian doubles (a float output
//                  converted exactly). Prints "check <outputs> <frames>".
//
// mesure.py compares the file with the one of the reference of the same precision.

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

#include "faust/dsp/dsp.h"
#include "faust/gui/meta.h"
#include "faust/gui/DecoratorUI.h"

#define MEMORY_READER
#include "faust/gui/SoundUI.h"

<<includeIntrinsic>>

<<includeclass>>

static int envInt(const char* name, int dflt)
{
    const char* v = getenv(name);
    return v ? atoi(v) : dflt;
}

// Writes every widget's declared default into its zone, and the press value into the buttons
// and checkboxes (as cpu_arch.cpp).
struct SetDefaultUI : public GenericUI {
    FAUSTFLOAT press = 1;
    virtual void addButton(const char*, FAUSTFLOAT* z) { *z = press; }
    virtual void addCheckButton(const char*, FAUSTFLOAT* z) { *z = press; }
    virtual void addVerticalSlider(const char*, FAUSTFLOAT* z, FAUSTFLOAT init, FAUSTFLOAT,
                                   FAUSTFLOAT, FAUSTFLOAT)
    {
        *z = init;
    }
    virtual void addHorizontalSlider(const char*, FAUSTFLOAT* z, FAUSTFLOAT init, FAUSTFLOAT,
                                     FAUSTFLOAT, FAUSTFLOAT)
    {
        *z = init;
    }
    virtual void addNumEntry(const char*, FAUSTFLOAT* z, FAUSTFLOAT init, FAUSTFLOAT, FAUSTFLOAT,
                             FAUSTFLOAT)
    {
        *z = init;
    }
};

int main(int argc, char* argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage : %s <output file>\n", argv[0]);
        return 2;
    }
    const int count  = 512;
    const int frames = envInt("CHECK_SAMPLES", 48000);
    const int sr     = envInt("FLASH_SR", 48000);

    mydsp* d = new mydsp();
    d->init(sr);
    SetDefaultUI ui;
    ui.press = FAUSTFLOAT(envInt("FLASH_PRESS", 1));
    d->buildUserInterface(&ui);
    SoundUI sound;
    d->buildUserInterface(&sound);
    int nins  = d->getNumInputs();
    int nouts = d->getNumOutputs();

    FAUSTFLOAT** in  = new FAUSTFLOAT*[nins ? nins : 1];
    FAUSTFLOAT** out = new FAUSTFLOAT*[nouts ? nouts : 1];
    for (int i = 0; i < nins; i++) {
        in[i] = new FAUSTFLOAT[count];
    }
    for (int i = 0; i < nouts; i++) {
        out[i] = new FAUSTFLOAT[count];
    }
    std::vector<std::vector<double>> all(nouts, std::vector<double>(frames));

    unsigned lcg = 123456789u;
    for (int done = 0; done < frames; done += count) {
        int n = (frames - done < count) ? frames - done : count;
        for (int i = 0; i < nins; i++) {
            for (int j = 0; j < n; j++) {
                lcg      = lcg * 1664525u + 1013904223u;
                in[i][j] = FAUSTFLOAT(int(lcg >> 9) % 65536 - 32768) / FAUSTFLOAT(32768);
            }
        }
        d->compute(n, in, out);
        for (int i = 0; i < nouts; i++) {
            for (int j = 0; j < n; j++) {
                // copied through its bytes : under -ffast-math the compiler may assume that no
                // value is a NaN or an infinity, and the file must show them as they are
                FAUSTFLOAT x;
                memcpy(&x, &out[i][j], sizeof(x));
                all[i][done + j] = double(x);
            }
        }
    }

    FILE* f = fopen(argv[1], "wb");
    if (f == nullptr) {
        perror(argv[1]);
        return 1;
    }
    for (int i = 0; i < nouts; i++) {
        if (fwrite(all[i].data(), sizeof(double), frames, f) != size_t(frames)) {
            perror(argv[1]);
            return 1;
        }
    }
    fclose(f);
    printf("check %d %d\n", nouts, frames);
    return 0;
}
