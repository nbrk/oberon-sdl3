#define _GNU_SOURCE

#include ".obnc/SDL3TTF.h"

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include "SDL3Interop.h"

typedef char ttf_style_bold_must_match_[(SDL3TTF__StyleBold_ == TTF_STYLE_BOLD) ? 1 : -1];
typedef char ttf_hinting_none_must_match_[(SDL3TTF__HintingNone_ == TTF_HINTING_NONE) ? 1 : -1];
typedef char ttf_direction_ltr_must_match_[(SDL3TTF__DirectionLeftToRight_ == TTF_DIRECTION_LTR) ? 1 : -1];

static char *copyString_(const char text_[], OBNC_INTEGER text_len, size_t *length_)
{
	size_t i_;
	char *copy_;

	*length_ = 0;
	if (text_ != NULL) {
		while (*length_ < (size_t) text_len && text_[*length_] != '\0') {
			(*length_)++;
		}
	}
	copy_ = SDL_malloc(*length_ + 1);
	if (copy_ == NULL) {
		return NULL;
	}
	for (i_ = 0; i_ < *length_; i_++) {
		copy_[i_] = text_[i_];
	}
	copy_[*length_] = '\0';
	return copy_;
}

static char *textBytes_(const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, size_t *outLength_)
{
	size_t i_;
	char *copy_;

	if (length_ < 0) {
		*outLength_ = 0;
		return NULL;
	}
	if ((size_t) length_ > (size_t) text_len) {
		length_ = text_len;
	}
	copy_ = SDL_malloc((size_t) length_ + 1);
	if (copy_ == NULL) {
		return NULL;
	}
	for (i_ = 0; i_ < (size_t) length_; i_++) {
		copy_[i_] = text_[i_];
	}
	copy_[length_] = '\0';
	*outLength_ = (size_t) length_;
	return copy_;
}

static void setOk_(int *ok_, int value_)
{
	if (ok_ != NULL) {
		*ok_ = value_ ? 1 : 0;
	}
}

static void destroyFont_(void *native_)
{
	TTF_CloseFont((TTF_Font *) native_);
}

static TTF_Font *fontRaw_(SDL3__Object_ object_)
{
	return (TTF_Font *) SDL3RawObject(object_);
}

static SDL_Color nativeColor_(const struct SDL3__Color_ *color_)
{
	SDL_Color result_;

	if (color_ == NULL) {
		result_.r = 0;
		result_.g = 0;
		result_.b = 0;
		result_.a = 255;
	} else {
		result_.r = (Uint8) color_->r_;
		result_.g = (Uint8) color_->g_;
		result_.b = (Uint8) color_->b_;
		result_.a = (Uint8) color_->a_;
	}
	return result_;
}

static SDL3__Object_ wrapSurface_(SDL_Surface *surface_, int *ok_)
{
	SDL3__Object_ result_;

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

static TTF_FontStyleFlags styleFlags_(OBNC_INTEGER style_)
{
	return (TTF_FontStyleFlags) (unsigned) style_;
}

void SDL3TTF__Init_(int *ok_)
{
	setOk_(ok_, TTF_Init());
}

void SDL3TTF__Quit_(void)
{
	TTF_Quit();
}

SDL3__Object_ SDL3TTF__OpenFont_(const char file_[], OBNC_INTEGER file_len, OBNC_REAL size_, int *ok_)
{
	size_t length_;
	char *copy_;
	TTF_Font *font_;
	SDL3__Object_ result_;

	copy_ = copyString_(file_, file_len, &length_);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	font_ = TTF_OpenFont(copy_, (float) size_);
	SDL_free(copy_);
	if (font_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	result_ = SDL3RawCreateObjectWithDestructor(font_, SDL3__ObjectFont_, 1, destroyFont_);
	if (result_ == NULL) {
		TTF_CloseFont(font_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

void SDL3TTF__CloseFont_(SDL3__Object_ font_)
{
	if (fontRaw_(font_) != NULL) {
		SDL3RawSetObject(font_, NULL, SDL3__ObjectFont_, 0);
	}
}

void SDL3TTF__SetFontSize_(SDL3__Object_ font_, OBNC_REAL size_, int *ok_)
{
	setOk_(ok_, fontRaw_(font_) != NULL && TTF_SetFontSize(fontRaw_(font_), (float) size_));
}

OBNC_REAL SDL3TTF__GetFontSize_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0.0 : (OBNC_REAL) TTF_GetFontSize(fontRaw_(font_));
}

void SDL3TTF__SetFontStyle_(SDL3__Object_ font_, SDL3TTF__Style_ style_)
{
	if (fontRaw_(font_) != NULL) {
		TTF_SetFontStyle(fontRaw_(font_), styleFlags_(style_));
	}
}

SDL3TTF__Style_ SDL3TTF__GetFontStyle_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (SDL3TTF__Style_) TTF_GetFontStyle(fontRaw_(font_));
}

void SDL3TTF__SetFontOutline_(SDL3__Object_ font_, OBNC_INTEGER outline_, int *ok_)
{
	setOk_(ok_, fontRaw_(font_) != NULL && TTF_SetFontOutline(fontRaw_(font_), (int) outline_));
}

OBNC_INTEGER SDL3TTF__GetFontOutline_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (OBNC_INTEGER) TTF_GetFontOutline(fontRaw_(font_));
}

void SDL3TTF__SetFontHinting_(SDL3__Object_ font_, OBNC_INTEGER hinting_)
{
	if (fontRaw_(font_) != NULL) {
		TTF_SetFontHinting(fontRaw_(font_), (TTF_HintingFlags) hinting_);
	}
}

OBNC_INTEGER SDL3TTF__GetFontHinting_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? -1 : (OBNC_INTEGER) TTF_GetFontHinting(fontRaw_(font_));
}

void SDL3TTF__SetFontSDF_(SDL3__Object_ font_, int enabled_, int *ok_)
{
	setOk_(ok_, fontRaw_(font_) != NULL && TTF_SetFontSDF(fontRaw_(font_), enabled_ != 0));
}

int SDL3TTF__GetFontSDF_(SDL3__Object_ font_)
{
	return fontRaw_(font_) != NULL && TTF_GetFontSDF(fontRaw_(font_));
}

void SDL3TTF__SetFontLineSkip_(SDL3__Object_ font_, OBNC_INTEGER lineSkip_)
{
	if (fontRaw_(font_) != NULL) {
		TTF_SetFontLineSkip(fontRaw_(font_), (int) lineSkip_);
	}
}

OBNC_INTEGER SDL3TTF__GetFontLineSkip_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (OBNC_INTEGER) TTF_GetFontLineSkip(fontRaw_(font_));
}

void SDL3TTF__SetFontKerning_(SDL3__Object_ font_, int enabled_)
{
	if (fontRaw_(font_) != NULL) {
		TTF_SetFontKerning(fontRaw_(font_), enabled_ != 0);
	}
}

int SDL3TTF__GetFontKerning_(SDL3__Object_ font_)
{
	return fontRaw_(font_) != NULL && TTF_GetFontKerning(fontRaw_(font_));
}

OBNC_INTEGER SDL3TTF__GetFontHeight_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (OBNC_INTEGER) TTF_GetFontHeight(fontRaw_(font_));
}

OBNC_INTEGER SDL3TTF__GetFontAscent_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (OBNC_INTEGER) TTF_GetFontAscent(fontRaw_(font_));
}

OBNC_INTEGER SDL3TTF__GetFontDescent_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (OBNC_INTEGER) TTF_GetFontDescent(fontRaw_(font_));
}

void SDL3TTF__SetFontDirection_(SDL3__Object_ font_, OBNC_INTEGER direction_, int *ok_)
{
	setOk_(ok_, fontRaw_(font_) != NULL && TTF_SetFontDirection(fontRaw_(font_), (TTF_Direction) direction_));
}

OBNC_INTEGER SDL3TTF__GetFontDirection_(SDL3__Object_ font_)
{
	return fontRaw_(font_) == NULL ? 0 : (OBNC_INTEGER) TTF_GetFontDirection(fontRaw_(font_));
}

void SDL3TTF__GetStringSize_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, OBNC_INTEGER *w_, OBNC_INTEGER *h_, int *ok_)
{
	int width_, height_;
	size_t actualLength_;
	char *copy_;

	if (fontRaw_(font_) == NULL) {
		setOk_(ok_, 0);
		return;
	}
	copy_ = textBytes_(text_, text_len, length_, &actualLength_);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (! TTF_GetStringSize(fontRaw_(font_), copy_, actualLength_, &width_, &height_)) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	SDL_free(copy_);
	*w_ = (OBNC_INTEGER) width_;
	*h_ = (OBNC_INTEGER) height_;
	setOk_(ok_, 1);
}

void SDL3TTF__GetStringSizeWrapped_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, OBNC_INTEGER wrapWidth_, OBNC_INTEGER *w_, OBNC_INTEGER *h_, int *ok_)
{
	int width_, height_;
	size_t actualLength_;
	char *copy_;

	if (fontRaw_(font_) == NULL) {
		setOk_(ok_, 0);
		return;
	}
	copy_ = textBytes_(text_, text_len, length_, &actualLength_);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (! TTF_GetStringSizeWrapped(fontRaw_(font_), copy_, actualLength_, (int) wrapWidth_, &width_, &height_)) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	SDL_free(copy_);
	*w_ = (OBNC_INTEGER) width_;
	*h_ = (OBNC_INTEGER) height_;
	setOk_(ok_, 1);
}

void SDL3TTF__MeasureString_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, OBNC_INTEGER maxWidth_, OBNC_INTEGER *measuredWidth_, OBNC_INTEGER *measuredLength_, int *ok_)
{
	int width_;
	size_t actualLength_, nativeMeasuredLength_;
	char *copy_;

	if (fontRaw_(font_) == NULL) {
		setOk_(ok_, 0);
		return;
	}
	copy_ = textBytes_(text_, text_len, length_, &actualLength_);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (! TTF_MeasureString(fontRaw_(font_), copy_, actualLength_, (int) maxWidth_, &width_, &nativeMeasuredLength_)) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	SDL_free(copy_);
	*measuredWidth_ = (OBNC_INTEGER) width_;
	*measuredLength_ = (OBNC_INTEGER) nativeMeasuredLength_;
	setOk_(ok_, 1);
}

static SDL3__Object_ renderText_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, const struct SDL3__Color_ *fg_, const struct SDL3__Color_ *bg_, int mode_, OBNC_INTEGER wrapWidth_, int *ok_)
{
	SDL_Surface *surface_;
	SDL_Color nativeFg_, nativeBg_;
	size_t actualLength_;
	char *copy_;

	if (fontRaw_(font_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	copy_ = textBytes_(text_, text_len, length_, &actualLength_);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	nativeFg_ = nativeColor_(fg_);
	nativeBg_ = nativeColor_(bg_);
	switch (mode_) {
	case 0:
		surface_ = wrapWidth_ >= 0
			? TTF_RenderText_Solid_Wrapped(fontRaw_(font_), copy_, actualLength_, nativeFg_, (int) wrapWidth_)
			: TTF_RenderText_Solid(fontRaw_(font_), copy_, actualLength_, nativeFg_);
		break;
	case 1:
		surface_ = wrapWidth_ >= 0
			? TTF_RenderText_Shaded_Wrapped(fontRaw_(font_), copy_, actualLength_, nativeFg_, nativeBg_, (int) wrapWidth_)
			: TTF_RenderText_Shaded(fontRaw_(font_), copy_, actualLength_, nativeFg_, nativeBg_);
		break;
	case 2:
		surface_ = wrapWidth_ >= 0
			? TTF_RenderText_Blended_Wrapped(fontRaw_(font_), copy_, actualLength_, nativeFg_, (int) wrapWidth_)
			: TTF_RenderText_Blended(fontRaw_(font_), copy_, actualLength_, nativeFg_);
		break;
	case 3:
		surface_ = wrapWidth_ >= 0
			? TTF_RenderText_LCD_Wrapped(fontRaw_(font_), copy_, actualLength_, nativeFg_, nativeBg_, (int) wrapWidth_)
			: TTF_RenderText_LCD(fontRaw_(font_), copy_, actualLength_, nativeFg_, nativeBg_);
		break;
	default:
		surface_ = NULL;
		break;
	}
	SDL_free(copy_);
	return wrapSurface_(surface_, ok_);
}

SDL3__Object_ SDL3TTF__RenderTextSolid_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, const struct SDL3__Color_ *fg_, int *ok_)
{
	return renderText_(font_, text_, text_len, length_, fg_, NULL, 0, -1, ok_);
}

SDL3__Object_ SDL3TTF__RenderTextBlended_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, const struct SDL3__Color_ *fg_, int *ok_)
{
	return renderText_(font_, text_, text_len, length_, fg_, NULL, 2, -1, ok_);
}

SDL3__Object_ SDL3TTF__RenderTextShaded_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, const struct SDL3__Color_ *fg_, const struct SDL3__Color_ *bg_, int *ok_)
{
	return renderText_(font_, text_, text_len, length_, fg_, bg_, 1, -1, ok_);
}

SDL3__Object_ SDL3TTF__RenderTextLCD_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, const struct SDL3__Color_ *fg_, const struct SDL3__Color_ *bg_, int *ok_)
{
	return renderText_(font_, text_, text_len, length_, fg_, bg_, 3, -1, ok_);
}

SDL3__Object_ SDL3TTF__RenderTextWrapped_(SDL3__Object_ font_, const char text_[], OBNC_INTEGER text_len, OBNC_INTEGER length_, OBNC_INTEGER wrapWidth_, OBNC_INTEGER mode_, const struct SDL3__Color_ *fg_, const struct SDL3__Color_ *bg_, int *ok_)
{
	if (mode_ < 0 || mode_ > 3) {
		setOk_(ok_, 0);
		return NULL;
	}
	return renderText_(font_, text_, text_len, length_, fg_, bg_, (int) mode_, wrapWidth_, ok_);
}

SDL3__Object_ SDL3TTF__RenderGlyphBlended_(SDL3__Object_ font_, OBNC_INTEGER ch_, const struct SDL3__Color_ *fg_, int *ok_)
{
	SDL_Surface *surface_;
	SDL_Color nativeFg_;

	if (fontRaw_(font_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	nativeFg_ = nativeColor_(fg_);
	surface_ = TTF_RenderGlyph_Blended(fontRaw_(font_), (Uint32) ch_, nativeFg_);
	return wrapSurface_(surface_, ok_);
}

void SDL3TTF__Init(void)
{
}
