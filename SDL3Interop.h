#ifndef SDL3_INTEROP_H
#define SDL3_INTEROP_H

#include ".obnc/SDL3.h"
#include <SDL3/SDL.h>

void *SDL3RawObject(SDL3__Object_ object_);
void SDL3RawSetObject(SDL3__Object_ object_, void *native_, int kind_, int owned_);
SDL3__Object_ SDL3RawCreateObject(void *native_, int kind_, int owned_);
SDL3__Object_ SDL3RawCreateObjectWithDestructor(void *native_, int kind_, int owned_, void (*destroy_)(void *));
void *SDL3RawHandle(SDL3__Handle_ handle_);

#define SDL3_OBJECT_WINDOW SDL3__ObjectWindow_
#define SDL3_OBJECT_RENDERER SDL3__ObjectRenderer_
#define SDL3_OBJECT_TEXTURE SDL3__ObjectTexture_
#define SDL3_OBJECT_SURFACE SDL3__ObjectSurface_
#define SDL3_OBJECT_FONT SDL3__ObjectFont_

#endif
