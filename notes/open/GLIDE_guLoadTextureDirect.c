// GLIDE_guLoadTextureDirect (system/ps2/_draw.c, 1216 bytes): 143 of 307 instructions differ
/*
OPEN: the steps are the original's, but the addresses of DCTextures[i]'s members are worked out in other ways, and with that nearly all registers are others. In the original one pointer runs with i
and has Flags, textype, width, height and heightpow2; KFlags, pad, widthdiv64 and widthpow2 are worked out from i anew. The original keeps the width that it has read from the file in a register for
the first switch; here it is read again.
Tried: all combinations of `hdr->width` or `DCTextures[i].width` for the shift and in both `switch`es, `/ 64` for `>> 6`, `hdr` or `textureram` in the two calls and for `*Info` (143 to 239).
Texture field addresses and width reload. One entry pointer gives 224, using it only for fields that advance together gives 151.
*/
/*
================
GLIDE_guLoadTextureDirect

Loads a picture from a file and sends it to the GS, unless a texture of this name is there already. Info gets its format and size. Some textures stay until the end of the game
(0x8000). maxfilt is not used. Returns the texture.
================
*/
void *GLIDE_guLoadTextureDirect(char *FileName, IMG_HDR *Info, int sclamp, int maxfilt)
{
    int i;
    IMG_HDR *hdr;

    hdr = (IMG_HDR *) textureram;
    for (i = 0; i < 250; i++) {
        if (strcmp(strupr(DCTextures[i].name), strupr(FileName)) == 0) {
            Info->format = DCTextures[i].textype;
            Info->width = DCTextures[i].width;
            Info->height = DCTextures[i].height;
            return &DCTextures[i];
        }
    }

    for (i = 0; i < 250; i++) {
        if (DCTextures[i].Flags == 0) {
            NumTextures++;
            DCTextures[i].Flags = 1;
            DCTextures[i].KFlags = 0;
            strcpy(DCTextures[i].name, FileName);
            strupr(DCTextures[i].name);
            if (strncmp(FileName, "NBAFN", 5) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }
            if (strncmp(FileName, "CONTICON", 8) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }
            if (strncmp(FileName, "TRANSIT", 7) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }
            if (strncmp(FileName, "PAUSEBG", 7) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }
            if (strncmp(FileName, "SCINFO.", 7) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }
            if (strncmp(FileName, "SPARK", 5) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }
            if (strncmp(FileName, "LOADING", 7) == 0) {
                DCTextures[i].Flags |= 0x8000;
            }

            if (FS_LoadFile(FileName, (unsigned int *) hdr) == 0) {
                DCTextures[i].width = 0;
                DCTextures[i].height = 0;
                DCTextures[i].textype = -1;
                return &DCTextures[0];
            }

            DCTextures[i].width = hdr->width;
            DCTextures[i].height = hdr->height;
            DCTextures[i].textype = hdr->format;
            DCTextures[i].pad[0] = hdr->pad[0];
            DCTextures[i].widthdiv64 = hdr->width >> 6;
            if (DCTextures[i].widthdiv64 <= 0) {
                DCTextures[i].widthdiv64 = 1;
            }
            switch (DCTextures[i].width) {
            case 8:
                DCTextures[i].widthpow2 = 3;
                break;
            case 16:
                DCTextures[i].widthpow2 = 4;
                break;
            case 32:
                DCTextures[i].widthpow2 = 5;
                break;
            case 64:
                DCTextures[i].widthpow2 = 6;
                break;
            case 128:
                DCTextures[i].widthpow2 = 7;
                break;
            case 256:
                DCTextures[i].widthpow2 = 8;
                break;
            case 512:
                DCTextures[i].widthpow2 = 9;
                break;
            case 1024:
                DCTextures[i].widthpow2 = 10;
                break;
            }
            switch (hdr->height) {
            case 8:
                DCTextures[i].heightpow2 = 3;
                break;
            case 16:
                DCTextures[i].heightpow2 = 4;
                break;
            case 32:
                DCTextures[i].heightpow2 = 5;
                break;
            case 64:
                DCTextures[i].heightpow2 = 6;
                break;
            case 128:
                DCTextures[i].heightpow2 = 7;
                break;
            case 256:
                DCTextures[i].heightpow2 = 8;
                break;
            case 512:
                DCTextures[i].heightpow2 = 9;
                break;
            case 1024:
                DCTextures[i].heightpow2 = 10;
                break;
            }

            *Info = *hdr;
            DCTextures[i].clampflag = sclamp;
            GS_TextureLoad(&DCTextures[i], (u_long128 *) &textureram[4]);
            return &DCTextures[i];
        }
    }
    return &DCTextures[0];
}
