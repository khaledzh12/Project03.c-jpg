#include <stdio.h>
#include <stdlib.h>

struct JPGheader {
    unsigned short SOI;
    unsigned short APP0;
    unsigned short length;
    char identifier[5];
};

struct JPGtrailer {
    unsigned short EOI;
};

int main() {

    void *ptr = malloc(sizeof(struct JPGheader));

    struct JPGheader *hptr = (struct JPGheader *)ptr;
    struct JPGtrailer *tptr = (struct JPGtrailer *)ptr;

    FILE *fh = fopen("my_photo.jpg", "rb");

    if (fh != NULL) {

        printf("--- JPG Layout Analysis ---\n");

        fread(ptr, sizeof(struct JPGheader), 1, fh);

        printf("Header Info:\n");
        printf("SOI Marker: %X\n", hptr->SOI);
        printf("APP0 Marker: %X\n", hptr->APP0);
        printf("Length: %X\n", hptr->length);
        printf("Identifier: %s\n", hptr->identifier);

        fseek(fh, -sizeof(struct JPGtrailer), SEEK_END);

        fread(ptr, sizeof(struct JPGtrailer), 1, fh);

        printf("\nTrailer Info:\n");
        printf("EOI Marker: %X\n", tptr->EOI);

        fclose(fh);

    } else {
        printf("ERROR: File not found\n");
    }

    free(ptr);

    return 0;
}