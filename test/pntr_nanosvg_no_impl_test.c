// Keep assert() active in Release builds
#undef NDEBUG
#include <assert.h>
#include <string.h>

#define PNTR_IMPLEMENTATION
#include "pntr.h"

// nanosvg is compiled in nanosvg_impl.c, so duplicate symbols fail the link
#define PNTR_NANOSVG_NO_NANOSVG_IMPLEMENTATION
#define PNTR_NANOSVG_IMPLEMENTATION
#include "pntr_nanosvg.h"

int main(void) {
    const char* redSquare = "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"10\" height=\"10\">"
        "<rect x=\"0\" y=\"0\" width=\"10\" height=\"10\" fill=\"#ff0000\"/></svg>";
    pntr_image* image = pntr_load_image_nanosvg_from_memory((const unsigned char*)redSquare, (unsigned int)strlen(redSquare), "px", 96.0f);
    assert(image != NULL);
    assert(image->width == 10);
    assert(image->height == 10);
    pntr_color color = pntr_image_get_color(image, 5, 5);
    assert(color.rgba.r == 255 && color.rgba.g == 0 && color.rgba.b == 0 && color.rgba.a == 255);
    pntr_unload_image(image);
    return 0;
}
