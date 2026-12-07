// Keep assert() active in Release builds
#undef NDEBUG
#include <cassert>
#include <cstring>

#define PNTR_IMPLEMENTATION
#include "pntr.h"

#define PNTR_NANOSVG_IMPLEMENTATION
#include "pntr_nanosvg.h"

int main() {
    const char* redSquare = "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"10\" height=\"10\">"
        "<rect x=\"0\" y=\"0\" width=\"10\" height=\"10\" fill=\"#ff0000\"/></svg>";
    pntr_image* image = pntr_load_image_nanosvg_from_memory((const unsigned char*)redSquare, (unsigned int)strlen(redSquare), "px", 96.0f);
    assert(image != NULL);
    assert(image->width == 10);
    assert(image->height == 10);
    pntr_unload_image(image);
    return 0;
}
