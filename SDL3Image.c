#define _GNU_SOURCE

#include ".obnc/SDL3Image.h"

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "SDL3Interop.h"
#include <string.h>

static char *copyString_(const char text_[], OBNC_INTEGER text_len)
{
	size_t i_, length_;
	char *copy_;

	length_ = 0;
	if (text_ != NULL) {
		while (length_ < (size_t) text_len && text_[length_] != '\0') {
			length_++;
		}
	}
	copy_ = SDL_malloc(length_ + 1);
	if (copy_ == NULL) {
		return NULL;
	}
	for (i_ = 0; i_ < length_; i_++) {
		copy_[i_] = text_[i_];
	}
	copy_[length_] = '\0';
	return copy_;
}

static void setOk_(int *ok_, int value_)
{
	if (ok_ != NULL) {
		*ok_ = value_ ? 1 : 0;
	}
}

SDL3__Object_ SDL3Image__Load_(const char file_[], OBNC_INTEGER file_len, int *ok_)
{
	char *copy_;
	SDL_Surface *surface_;
	SDL3__Object_ result_;

	copy_ = copyString_(file_, file_len);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	surface_ = IMG_Load(copy_);
	SDL_free(copy_);
	if (surface_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	result_ = SDL3RawCreateObject(surface_, SDL3__ObjectSurface_, 1);
	if (result_ == NULL) {
		SDL_DestroySurface(surface_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

SDL3__Object_ SDL3Image__LoadFromMemory_(char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, int *ok_)
{
	SDL_IOStream *io_;
	SDL_Surface *surface_;
	SDL3__Object_ result_;

	if (data_ == NULL || length_ < 0 || length_ > data_len) {
		setOk_(ok_, 0);
		return NULL;
	}
	io_ = SDL_IOFromConstMem(data_, (size_t) length_);
	if (io_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	surface_ = IMG_Load_IO(io_, true);
	if (surface_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	result_ = SDL3RawCreateObject(surface_, SDL3__ObjectSurface_, 1);
	if (result_ == NULL) {
		SDL_DestroySurface(surface_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

SDL3__Object_ SDL3Image__LoadTexture_(SDL3__Object_ renderer_, const char file_[], OBNC_INTEGER file_len, int *ok_)
{
	char *copy_;
	SDL_Renderer *nativeRenderer_;
	SDL_Texture *texture_;
	SDL3__Object_ result_;

	nativeRenderer_ = (SDL_Renderer *) SDL3RawObject(renderer_);
	copy_ = copyString_(file_, file_len);
	if (nativeRenderer_ == NULL || copy_ == NULL) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return NULL;
	}
	texture_ = IMG_LoadTexture(nativeRenderer_, copy_);
	SDL_free(copy_);
	if (texture_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	result_ = SDL3RawCreateObject(texture_, SDL3__ObjectTexture_, 1);
	if (result_ == NULL) {
		SDL_DestroyTexture(texture_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

SDL3__Object_ SDL3Image__LoadFromMemoryIO_(char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, const char typeName_[], OBNC_INTEGER typeName_len, int *ok_)
{
	SDL_IOStream *io_;
	SDL_Surface *surface_;
	SDL3__Object_ result_;
	char *typeCopy_;

	if (data_ == NULL || length_ < 0 || length_ > data_len) {
		setOk_(ok_, 0);
		return NULL;
	}
	typeCopy_ = copyString_(typeName_, typeName_len);
	if (typeCopy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	io_ = SDL_IOFromConstMem(data_, (size_t) length_);
	if (io_ == NULL) {
		SDL_free(typeCopy_);
		setOk_(ok_, 0);
		return NULL;
	}
	surface_ = IMG_LoadTyped_IO(io_, true, typeCopy_[0] == '\0' ? NULL : typeCopy_);
	SDL_free(typeCopy_);
	if (surface_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	result_ = SDL3RawCreateObject(surface_, SDL3__ObjectSurface_, 1);
	if (result_ == NULL) {
		SDL_DestroySurface(surface_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

SDL3__Object_ SDL3Image__LoadTextureFromMemory_(SDL3__Object_ renderer_, char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, const char typeName_[], OBNC_INTEGER typeName_len, int *ok_)
{
	SDL_Renderer *nativeRenderer_;
	SDL_IOStream *io_;
	SDL_Texture *texture_;
	SDL3__Object_ result_;
	char *typeCopy_;

	nativeRenderer_ = (SDL_Renderer *) SDL3RawObject(renderer_);
	if (nativeRenderer_ == NULL || data_ == NULL || length_ < 0 || length_ > data_len) {
		setOk_(ok_, 0);
		return NULL;
	}
	typeCopy_ = copyString_(typeName_, typeName_len);
	if (typeCopy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	io_ = SDL_IOFromConstMem(data_, (size_t) length_);
	if (io_ == NULL) {
		SDL_free(typeCopy_);
		setOk_(ok_, 0);
		return NULL;
	}
	texture_ = IMG_LoadTextureTyped_IO(nativeRenderer_, io_, true, typeCopy_[0] == '\0' ? NULL : typeCopy_);
	SDL_free(typeCopy_);
	if (texture_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	result_ = SDL3RawCreateObject(texture_, SDL3__ObjectTexture_, 1);
	if (result_ == NULL) {
		SDL_DestroyTexture(texture_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

int SDL3Image__IsFormat_(char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, const char format_[], OBNC_INTEGER format_len)
{
	SDL_IOStream *io_;
	char *formatCopy_;
	int result_;

	if (data_ == NULL || length_ < 0 || length_ > data_len) {
		return 0;
	}
	formatCopy_ = copyString_(format_, format_len);
	if (formatCopy_ == NULL) {
		return 0;
	}
	io_ = SDL_IOFromConstMem(data_, (size_t) length_);
	if (io_ == NULL) {
		SDL_free(formatCopy_);
		return 0;
	}
	if (SDL_strcasecmp(formatCopy_, "avif") == 0) result_ = IMG_isAVIF(io_);
	else if (SDL_strcasecmp(formatCopy_, "ico") == 0) result_ = IMG_isICO(io_);
	else if (SDL_strcasecmp(formatCopy_, "cur") == 0) result_ = IMG_isCUR(io_);
	else if (SDL_strcasecmp(formatCopy_, "bmp") == 0) result_ = IMG_isBMP(io_);
	else if (SDL_strcasecmp(formatCopy_, "gif") == 0) result_ = IMG_isGIF(io_);
	else if (SDL_strcasecmp(formatCopy_, "jpg") == 0 || SDL_strcasecmp(formatCopy_, "jpeg") == 0) result_ = IMG_isJPG(io_);
	else if (SDL_strcasecmp(formatCopy_, "jxl") == 0) result_ = IMG_isJXL(io_);
	else if (SDL_strcasecmp(formatCopy_, "lbm") == 0) result_ = IMG_isLBM(io_);
	else if (SDL_strcasecmp(formatCopy_, "pcx") == 0) result_ = IMG_isPCX(io_);
	else if (SDL_strcasecmp(formatCopy_, "png") == 0) result_ = IMG_isPNG(io_);
	else if (SDL_strcasecmp(formatCopy_, "pnm") == 0) result_ = IMG_isPNM(io_);
	else if (SDL_strcasecmp(formatCopy_, "svg") == 0) result_ = IMG_isSVG(io_);
	else if (SDL_strcasecmp(formatCopy_, "qoi") == 0) result_ = IMG_isQOI(io_);
	else if (SDL_strcasecmp(formatCopy_, "tif") == 0 || SDL_strcasecmp(formatCopy_, "tiff") == 0) result_ = IMG_isTIF(io_);
	else if (SDL_strcasecmp(formatCopy_, "xcf") == 0) result_ = IMG_isXCF(io_);
	else if (SDL_strcasecmp(formatCopy_, "xpm") == 0) result_ = IMG_isXPM(io_);
	else if (SDL_strcasecmp(formatCopy_, "xv") == 0) result_ = IMG_isXV(io_);
	else if (SDL_strcasecmp(formatCopy_, "webp") == 0) result_ = IMG_isWEBP(io_);
	else result_ = 0;
	SDL_CloseIO(io_);
	SDL_free(formatCopy_);
	return result_ ? 1 : 0;
}

void SDL3Image__SavePNG_(SDL3__Object_ surface_, const char file_[], OBNC_INTEGER file_len, int *ok_)
{
	char *copy_;
	SDL_Surface *nativeSurface_;

	(void) file_len;
	nativeSurface_ = (SDL_Surface *) SDL3RawObject(surface_);
	copy_ = copyString_(file_, file_len);
	if (nativeSurface_ == NULL || copy_ == NULL) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	setOk_(ok_, IMG_SavePNG(nativeSurface_, copy_));
	SDL_free(copy_);
}

void SDL3Image__SaveJPEG_(SDL3__Object_ surface_, const char file_[], OBNC_INTEGER file_len, OBNC_INTEGER quality_, int *ok_)
{
	char *copy_;
	SDL_Surface *nativeSurface_;

	nativeSurface_ = (SDL_Surface *) SDL3RawObject(surface_);
	copy_ = copyString_(file_, file_len);
	if (nativeSurface_ == NULL || copy_ == NULL) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	setOk_(ok_, IMG_SaveJPG(nativeSurface_, copy_, (int) quality_));
	SDL_free(copy_);
}

void SDL3Image__Init(void)
{
}
