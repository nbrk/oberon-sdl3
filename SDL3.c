#define _GNU_SOURCE

#include ".obnc/SDL3.h"
#include "SDL3Interop.h"

#include <SDL3/SDL.h>
#include <gc.h>
#include <stddef.h>
#include <string.h>

const int SDL3__ObjectDesc_id;
const int *const SDL3__ObjectDesc_ids[1] = {&SDL3__ObjectDesc_id};
const OBNC_Td SDL3__ObjectDesc_td = {SDL3__ObjectDesc_ids, 1};

const int SDL3__EventDesc_id;
const int *const SDL3__EventDesc_ids[1] = {&SDL3__EventDesc_id};
const OBNC_Td SDL3__EventDesc_td = {SDL3__EventDesc_ids, 1};

const int SDL3__Rect_id;
const int *const SDL3__Rect_ids[1] = {&SDL3__Rect_id};
const OBNC_Td SDL3__Rect_td = {SDL3__Rect_ids, 1};

const int SDL3__Color_id;
const int *const SDL3__Color_ids[1] = {&SDL3__Color_id};
const OBNC_Td SDL3__Color_td = {SDL3__Color_ids, 1};

const int SDL3__HandleDesc_id;
const int *const SDL3__HandleDesc_ids[1] = {&SDL3__HandleDesc_id};
const OBNC_Td SDL3__HandleDesc_td = {SDL3__HandleDesc_ids, 1};

typedef struct ObjectHeap_ {
	const OBNC_Td *td;
	struct SDL3__ObjectDesc_ fields;
	void *native;
	void (*destroy)(void *);
} ObjectHeap_;

typedef struct HandleHeap_ {
	const OBNC_Td *td;
	struct SDL3__HandleDesc_ fields;
	void *native;
	SDL_FunctionPointer proc;
} HandleHeap_;

typedef char sdl3_real_must_fit_float_[(sizeof(OBNC_REAL) >= sizeof(float)) ? 1 : -1];

typedef char sdl3_mod_ctrl_must_match_[(SDL3__ModCtrl_ == SDL_KMOD_CTRL) ? 1 : -1];
typedef char sdl3_key_escape_must_match_[(SDL3__KeyEscape_ == SDLK_ESCAPE) ? 1 : -1];
typedef char sdl3_key_return_must_match_[(SDL3__KeyReturn_ == SDLK_RETURN) ? 1 : -1];
typedef char sdl3_key_keypad_enter_must_match_[(SDL3__KeyKeypadEnter_ == SDLK_KP_ENTER) ? 1 : -1];
typedef char sdl3_init_video_must_match_[(SDL3__InitVideo_ == SDL_INIT_VIDEO) ? 1 : -1];
typedef char sdl3_window_resizable_must_match_[(SDL3__WindowResizable_ == SDL_WINDOW_RESIZABLE) ? 1 : -1];
typedef char sdl3_blend_blend_must_match_[(SDL3__BlendModeBlend_ == SDL_BLENDMODE_BLEND) ? 1 : -1];
typedef char sdl3_blend_mod_must_match_[(SDL3__BlendModeMod_ == SDL_BLENDMODE_MOD) ? 1 : -1];
typedef char sdl3_pixel_argb8888_must_match_[(SDL3__PixelFormatARGB8888_ == SDL_PIXELFORMAT_ARGB8888) ? 1 : -1];

typedef char sdl3_event_quit_must_match_[(SDL3__EventQuit_ == SDL_EVENT_QUIT) ? 1 : -1];
typedef char sdl3_event_resized_must_match_[(SDL3__EventWindowResized_ == SDL_EVENT_WINDOW_RESIZED) ? 1 : -1];
typedef char sdl3_event_scale_must_match_[(SDL3__EventWindowDisplayScaleChanged_ == SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED) ? 1 : -1];
typedef char sdl3_event_close_must_match_[(SDL3__EventWindowCloseRequested_ == SDL_EVENT_WINDOW_CLOSE_REQUESTED) ? 1 : -1];
typedef char sdl3_event_pixel_must_match_[(SDL3__EventWindowPixelSizeChanged_ == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) ? 1 : -1];
typedef char sdl3_pixel_rgba32_must_match_[(SDL3__PixelFormatRGBA32_ == SDL_PIXELFORMAT_RGBA32) ? 1 : -1];
typedef char sdl3_gl_attr_major_must_match_[(SDL3__GLAttrContextMajorVersion_ == SDL_GL_CONTEXT_MAJOR_VERSION) ? 1 : -1];
typedef char sdl3_gl_attr_red_must_match_[(SDL3__GLAttrRedSize_ == SDL_GL_RED_SIZE) ? 1 : -1];
typedef char sdl3_gl_attr_double_buffer_must_match_[(SDL3__GLAttrDoubleBuffer_ == SDL_GL_DOUBLEBUFFER) ? 1 : -1];
typedef char sdl3_gl_attr_depth_must_match_[(SDL3__GLAttrDepthSize_ == SDL_GL_DEPTH_SIZE) ? 1 : -1];
typedef char sdl3_gl_attr_stencil_must_match_[(SDL3__GLAttrStencilSize_ == SDL_GL_STENCIL_SIZE) ? 1 : -1];
typedef char sdl3_gl_attr_minor_must_match_[(SDL3__GLAttrContextMinorVersion_ == SDL_GL_CONTEXT_MINOR_VERSION) ? 1 : -1];
typedef char sdl3_gl_attr_flags_must_match_[(SDL3__GLAttrContextFlags_ == SDL_GL_CONTEXT_FLAGS) ? 1 : -1];
typedef char sdl3_gl_attr_profile_must_match_[(SDL3__GLAttrContextProfileMask_ == SDL_GL_CONTEXT_PROFILE_MASK) ? 1 : -1];
typedef char sdl3_gl_attr_share_must_match_[(SDL3__GLAttrShareWithCurrentContext_ == SDL_GL_SHARE_WITH_CURRENT_CONTEXT) ? 1 : -1];
typedef char sdl3_gl_attr_release_must_match_[(SDL3__GLAttrContextReleaseBehavior_ == SDL_GL_CONTEXT_RELEASE_BEHAVIOR) ? 1 : -1];
typedef char sdl3_gl_attr_reset_must_match_[(SDL3__GLAttrContextResetNotification_ == SDL_GL_CONTEXT_RESET_NOTIFICATION) ? 1 : -1];
typedef char sdl3_gl_attr_no_error_must_match_[(SDL3__GLAttrContextNoError_ == SDL_GL_CONTEXT_NO_ERROR) ? 1 : -1];
typedef char sdl3_gl_attr_float_buffers_must_match_[(SDL3__GLAttrFloatBuffers_ == SDL_GL_FLOATBUFFERS) ? 1 : -1];
typedef char sdl3_gl_attr_egl_platform_must_match_[(SDL3__GLAttrEGLPlatform_ == SDL_GL_EGL_PLATFORM) ? 1 : -1];
typedef char sdl3_gl_profile_core_must_match_[(SDL3__GLProfileCore_ == SDL_GL_CONTEXT_PROFILE_CORE) ? 1 : -1];
typedef char sdl3_gl_profile_compatibility_must_match_[(SDL3__GLProfileCompatibility_ == SDL_GL_CONTEXT_PROFILE_COMPATIBILITY) ? 1 : -1];
typedef char sdl3_gl_profile_es_must_match_[(SDL3__GLProfileES_ == SDL_GL_CONTEXT_PROFILE_ES) ? 1 : -1];
typedef char sdl3_gl_debug_flag_must_match_[(SDL3__GLContextDebugFlag_ == SDL_GL_CONTEXT_DEBUG_FLAG) ? 1 : -1];
typedef char sdl3_gl_forward_flag_must_match_[(SDL3__GLContextForwardCompatibleFlag_ == SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG) ? 1 : -1];
typedef char sdl3_gl_robust_flag_must_match_[(SDL3__GLContextRobustAccessFlag_ == SDL_GL_CONTEXT_ROBUST_ACCESS_FLAG) ? 1 : -1];
typedef char sdl3_gl_reset_isolation_flag_must_match_[(SDL3__GLContextResetIsolationFlag_ == SDL_GL_CONTEXT_RESET_ISOLATION_FLAG) ? 1 : -1];

static void destroyNative_(int kind_, void *native_)
{
	if (native_ == NULL) {
		return;
	}
	switch (kind_) {
	case SDL3__ObjectWindow_:
		SDL_DestroyWindow((SDL_Window *) native_);
		break;
	case SDL3__ObjectRenderer_:
		SDL_DestroyRenderer((SDL_Renderer *) native_);
		break;
	case SDL3__ObjectTexture_:
		SDL_DestroyTexture((SDL_Texture *) native_);
		break;
	case SDL3__ObjectSurface_:
		SDL_DestroySurface((SDL_Surface *) native_);
		break;
	case SDL3__ObjectGLContext_:
		if (SDL_GL_GetCurrentContext() == (SDL_GLContext) native_) {
			SDL_GL_MakeCurrent(NULL, NULL);
		}
		SDL_GL_DestroyContext((SDL_GLContext) native_);
		break;
	default:
		break;
	}
}

static void destroyObjectNative_(ObjectHeap_ *heap_)
{
	if (heap_->native == NULL) {
		return;
	}
	if (heap_->destroy != NULL) {
		heap_->destroy(heap_->native);
	} else if (heap_->fields.own_) {
		destroyNative_((int) heap_->fields.kind_, heap_->native);
	}
}

static ObjectHeap_ *objectHeap_(SDL3__Object_ object_)
{
	return (ObjectHeap_ *) ((char *) object_ - offsetof(ObjectHeap_, fields));
}

static HandleHeap_ *handleHeap_(SDL3__Handle_ handle_)
{
	return (HandleHeap_ *) ((char *) handle_ - offsetof(HandleHeap_, fields));
}

static SDL3__Handle_ newHandle_(void *native_)
{
	HandleHeap_ *heap_;

	heap_ = (HandleHeap_ *) OBNC_Allocate(sizeof *heap_, OBNC_REGULAR_ALLOC);
	if (heap_ == NULL) {
		return NULL;
	}
	memset(heap_, 0, sizeof *heap_);
	heap_->td = &SDL3__HandleDesc_td;
	heap_->native = native_;
	return &heap_->fields;
}

static SDL3__Handle_ newProcHandle_(SDL_FunctionPointer proc_)
{
	HandleHeap_ *heap_;

	heap_ = (HandleHeap_ *) OBNC_Allocate(sizeof *heap_, OBNC_REGULAR_ALLOC);
	if (heap_ == NULL) {
		return NULL;
	}
	memset(heap_, 0, sizeof *heap_);
	heap_->td = &SDL3__HandleDesc_td;
	heap_->proc = proc_;
	return &heap_->fields;
}

static void objectFinalizer_(void *heap_, void *clientData_)
{
	ObjectHeap_ *h;
	SDL3__ObjectDesc_ *fields;

	(void) clientData_;
	h = (ObjectHeap_ *) heap_;
	fields = &h->fields;
	if (fields->own_ && ! fields->released_) {
		destroyObjectNative_(h);
		fields->released_ = 1;
		h->native = NULL;
	}
}

static SDL3__Object_ newObject_(void *native_, OBNC_INTEGER kind_, int owned_)
{
	ObjectHeap_ *heap_;
	GC_finalization_proc oldFinalizer_;
	void *oldClientData_;

	heap_ = (ObjectHeap_ *) OBNC_Allocate(sizeof *heap_, OBNC_REGULAR_ALLOC);
	if (heap_ == NULL) {
		if (owned_) {
			destroyNative_((int) kind_, native_);
		}
		return NULL;
	}
	memset(heap_, 0, sizeof *heap_);
	heap_->td = &SDL3__ObjectDesc_td;
	heap_->fields.own_ = owned_ ? 1 : 0;
	heap_->fields.kind_ = kind_;
	heap_->fields.released_ = native_ == NULL ? 1 : 0;
	heap_->native = native_;
	GC_register_finalizer(heap_, objectFinalizer_, NULL, &oldFinalizer_, &oldClientData_);
	return &heap_->fields;
}

static int pollNative_(SDL_Event *event_)
{
	int result_;

	do {
		result_ = SDL_PollEvent(event_);
	} while (result_ == 0 && SDL_PollEvent(NULL));
	return result_ && event_->type != 0;
}

static struct SDL3__EventDesc_Heap *newEventHeap_(void)
{
	struct SDL3__EventDesc_Heap *heap_;

	heap_ = (struct SDL3__EventDesc_Heap *) OBNC_Allocate(sizeof *heap_, OBNC_REGULAR_ALLOC);
	if (heap_ != NULL) {
		memset(heap_, 0, sizeof *heap_);
		heap_->td = &SDL3__EventDesc_td;
	}
	return heap_;
}

static void setOk_(int *ok_, int value_)
{
	if (ok_ != NULL) {
		*ok_ = value_ ? 1 : 0;
	}
}

static char *copyOberonString_(const char text_[], OBNC_INTEGER textLen_)
{
	size_t i_, length_;
	char *copy_;

	length_ = 0;
	if (text_ != NULL) {
		while (length_ < (size_t) textLen_ && text_[length_] != '\0') {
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

static void *nativeOf_(SDL3__Object_ object_, int kind_)
{
	ObjectHeap_ *heap_;

	if (object_ == NULL || object_->released_ || object_->kind_ != kind_) {
		return NULL;
	}
	heap_ = objectHeap_(object_);
	return heap_->native;
}

static SDL_Window *windowRaw_(SDL3__Object_ object_)
{
	return (SDL_Window *) nativeOf_(object_, SDL3__ObjectWindow_);
}

static SDL_Renderer *rendererRaw_(SDL3__Object_ object_)
{
	return (SDL_Renderer *) nativeOf_(object_, SDL3__ObjectRenderer_);
}

static SDL_Texture *textureRaw_(SDL3__Object_ object_)
{
	return (SDL_Texture *) nativeOf_(object_, SDL3__ObjectTexture_);
}

static SDL_Surface *surfaceRaw_(SDL3__Object_ object_)
{
	return (SDL_Surface *) nativeOf_(object_, SDL3__ObjectSurface_);
}

static SDL_GLContext glContextRaw_(SDL3__Object_ object_)
{
	return (SDL_GLContext) nativeOf_(object_, SDL3__ObjectGLContext_);
}

static void copyEventText_(SDL3__Event_ event_, const char *text_)
{
	size_t textLen_, copyLen_;

	if (text_ == NULL) {
		event_->text_[0] = '\0';
		event_->textLen_ = 0;
		return;
	}
	textLen_ = strlen(text_);
	copyLen_ = textLen_ < sizeof(event_->text_) - 1 ? textLen_ : sizeof(event_->text_) - 1;
	memcpy(event_->text_, text_, copyLen_);
	event_->text_[copyLen_] = '\0';
	event_->textLen_ = (OBNC_INTEGER) copyLen_;
}

static void fillEvent_(SDL3__Event_ event_, const SDL_Event *native_)
{

	memset(event_, 0, sizeof *event_);
	event_->timestampMs_ = (OBNC_INTEGER) (native_->common.timestamp / 1000000ULL);
	switch (native_->type) {
	case SDL_EVENT_KEY_DOWN:
	case SDL_EVENT_KEY_UP:
		event_->type_ = (OBNC_INTEGER) native_->type;
		event_->windowID_ = (OBNC_INTEGER) native_->key.windowID;
		event_->key_ = (OBNC_INTEGER) native_->key.key;
		event_->scancode_ = (OBNC_INTEGER) native_->key.scancode;
		event_->modifiers_ = (OBNC_INTEGER) native_->key.mod;
		event_->down_ = native_->key.down ? 1 : 0;
		event_->repeat_ = native_->key.repeat ? 1 : 0;
		break;
	case SDL_EVENT_TEXT_INPUT:
		event_->type_ = (OBNC_INTEGER) native_->type;
		event_->windowID_ = (OBNC_INTEGER) native_->text.windowID;
		copyEventText_(event_, native_->text.text);
		break;
	case SDL_EVENT_MOUSE_MOTION:
		event_->type_ = (OBNC_INTEGER) native_->type;
		event_->windowID_ = (OBNC_INTEGER) native_->motion.windowID;
		event_->x_ = (OBNC_REAL) native_->motion.x;
		event_->y_ = (OBNC_REAL) native_->motion.y;
		event_->xrel_ = (OBNC_REAL) native_->motion.xrel;
		event_->yrel_ = (OBNC_REAL) native_->motion.yrel;
		break;
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
	case SDL_EVENT_MOUSE_BUTTON_UP:
		event_->type_ = (OBNC_INTEGER) native_->type;
		event_->windowID_ = (OBNC_INTEGER) native_->button.windowID;
		event_->x_ = (OBNC_REAL) native_->button.x;
		event_->y_ = (OBNC_REAL) native_->button.y;
		event_->button_ = (OBNC_INTEGER) native_->button.button;
		event_->clicks_ = (OBNC_INTEGER) native_->button.clicks;
		event_->down_ = native_->button.down ? 1 : 0;
		break;
	case SDL_EVENT_MOUSE_WHEEL:
		event_->type_ = (OBNC_INTEGER) native_->type;
		event_->windowID_ = (OBNC_INTEGER) native_->wheel.windowID;
		event_->x_ = (OBNC_REAL) native_->wheel.x;
		event_->y_ = (OBNC_REAL) native_->wheel.y;
		event_->xrel_ = (OBNC_REAL) native_->wheel.mouse_x;
		event_->yrel_ = (OBNC_REAL) native_->wheel.mouse_y;
		event_->direction_ = (OBNC_INTEGER) native_->wheel.direction;
		break;
	case SDL_EVENT_WINDOW_RESIZED:
	case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
	case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
	case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
		event_->type_ = (OBNC_INTEGER) native_->type;
		event_->windowID_ = (OBNC_INTEGER) native_->window.windowID;
		event_->data1_ = (OBNC_INTEGER) native_->window.data1;
		event_->data2_ = (OBNC_INTEGER) native_->window.data2;
		break;
	default:
		event_->type_ = (OBNC_INTEGER) native_->type;
		break;
	}
}

void SDL3__Init_(unsigned OBNC_INTEGER flags_, int *ok_)
{
	setOk_(ok_, SDL_Init((SDL_InitFlags) flags_));
}

void SDL3__Init(void)
{
}

void SDL3__Quit_(void)
{
	SDL_Quit();
}

void SDL3__ErrorText_(char buffer_[], OBNC_INTEGER buffer_len)
{
	const char *message_;
	size_t i_;

	if (buffer_len <= 0) {
		return;
	}
	message_ = SDL_GetError();
	if (message_ == NULL) {
		buffer_[0] = '\0';
		return;
	}
	for (i_ = 0; i_ + 1 < (size_t) buffer_len && message_[i_] != '\0'; i_++) {
		buffer_[i_] = message_[i_];
	}
	buffer_[i_] = '\0';
}

SDL3__Object_ SDL3__NewWindow_(const char title_[], OBNC_INTEGER title_len, OBNC_INTEGER w_, OBNC_INTEGER h_, unsigned OBNC_INTEGER flags_, int *ok_)
{
	SDL_Window *window_;
	char *titleCopy_;

	titleCopy_ = copyOberonString_(title_, title_len);
	if (titleCopy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	window_ = SDL_CreateWindow(titleCopy_, (int) w_, (int) h_, (SDL_WindowFlags) flags_);
	SDL_free(titleCopy_);
	if (window_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(window_, SDL3__ObjectWindow_, 1);
}

void SDL3__NewWindowAndRenderer_(const char title_[], OBNC_INTEGER title_len, OBNC_INTEGER w_, OBNC_INTEGER h_, unsigned OBNC_INTEGER flags_, SDL3__Object_ *window_, SDL3__Object_ *renderer_, int *ok_)
{
	SDL_Window *nativeWindow_;
	SDL_Renderer *nativeRenderer_;
	char *titleCopy_;

	*window_ = NULL;
	*renderer_ = NULL;
	titleCopy_ = copyOberonString_(title_, title_len);
	if (titleCopy_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (! SDL_CreateWindowAndRenderer(titleCopy_, (int) w_, (int) h_, (SDL_WindowFlags) flags_, &nativeWindow_, &nativeRenderer_)) {
		SDL_free(titleCopy_);
		setOk_(ok_, 0);
		return;
	}
	SDL_free(titleCopy_);
	*window_ = newObject_(nativeWindow_, SDL3__ObjectWindow_, 1);
	*renderer_ = newObject_(nativeRenderer_, SDL3__ObjectRenderer_, 1);
	if (*window_ == NULL || *renderer_ == NULL) {
		*window_ = NULL;
		*renderer_ = NULL;
		setOk_(ok_, 0);
		return;
	}
	setOk_(ok_, 1);
}

SDL3__Object_ SDL3__NewRenderer_(SDL3__Object_ window_, const char name_[], OBNC_INTEGER name_len, int *ok_)
{
	SDL_Renderer *renderer_;
	char *nameCopy_;

	if (windowRaw_(window_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	nameCopy_ = copyOberonString_(name_, name_len);
	if (nameCopy_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	renderer_ = SDL_CreateRenderer(windowRaw_(window_), nameCopy_[0] == '\0' ? NULL : nameCopy_);
	SDL_free(nameCopy_);
	if (renderer_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(renderer_, SDL3__ObjectRenderer_, 1);
}

SDL3__Object_ SDL3__NewSoftwareRenderer_(SDL3__Object_ surface_, int *ok_)
{
	SDL_Renderer *renderer_;

	if (surfaceRaw_(surface_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	renderer_ = SDL_CreateSoftwareRenderer(surfaceRaw_(surface_));
	if (renderer_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(renderer_, SDL3__ObjectRenderer_, 1);
}

void SDL3__Destroy_(SDL3__Object_ object_)
{
	ObjectHeap_ *heap_;

	if (object_ == NULL || object_->released_) {
		return;
	}
	heap_ = objectHeap_(object_);
	if (object_->own_) {
		destroyObjectNative_(heap_);
	}
	heap_->native = NULL;
	object_->released_ = 1;
}

void SDL3__WindowSize_(SDL3__Object_ window_, OBNC_INTEGER *w_, OBNC_INTEGER *h_, int *ok_)
{
	int width_, height_;

	if (windowRaw_(window_) == NULL || ! SDL_GetWindowSize(windowRaw_(window_), &width_, &height_)) {
		setOk_(ok_, 0);
		return;
	}
	*w_ = (OBNC_INTEGER) width_;
	*h_ = (OBNC_INTEGER) height_;
	setOk_(ok_, 1);
}

void SDL3__WindowSizeInPixels_(SDL3__Object_ window_, OBNC_INTEGER *w_, OBNC_INTEGER *h_, int *ok_)
{
	int width_, height_;

	if (windowRaw_(window_) == NULL || ! SDL_GetWindowSizeInPixels(windowRaw_(window_), &width_, &height_)) {
		setOk_(ok_, 0);
		return;
	}
	*w_ = (OBNC_INTEGER) width_;
	*h_ = (OBNC_INTEGER) height_;
	setOk_(ok_, 1);
}

void SDL3__WindowID_(SDL3__Object_ window_, OBNC_INTEGER *id_)
{
	*id_ = windowRaw_(window_) == NULL ? 0 : (OBNC_INTEGER) SDL_GetWindowID(windowRaw_(window_));
}

OBNC_REAL SDL3__WindowDisplayScale_(SDL3__Object_ window_)
{
	if (windowRaw_(window_) == NULL) {
		return 0.0;
	}
	return (OBNC_REAL) SDL_GetWindowDisplayScale(windowRaw_(window_));
}

void SDL3__SetWindowTitle_(SDL3__Object_ window_, const char title_[], OBNC_INTEGER title_len, int *ok_)
{
	char *copy_;
	int result_;

	copy_ = copyOberonString_(title_, title_len);
	if (windowRaw_(window_) == NULL || copy_ == NULL) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	result_ = SDL_SetWindowTitle(windowRaw_(window_), copy_) ? 1 : 0;
	SDL_free(copy_);
	setOk_(ok_, result_);
}

void SDL3__SetWindowSize_(SDL3__Object_ window_, OBNC_INTEGER w_, OBNC_INTEGER h_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_SetWindowSize(windowRaw_(window_), (int) w_, (int) h_));
}

void SDL3__SetWindowResizable_(SDL3__Object_ window_, int resizable_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_SetWindowResizable(windowRaw_(window_), resizable_ != 0));
}

void SDL3__ShowWindow_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_ShowWindow(windowRaw_(window_)));
}

void SDL3__HideWindow_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_HideWindow(windowRaw_(window_)));
}

void SDL3__RaiseWindow_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_RaiseWindow(windowRaw_(window_)));
}

SDL3__Object_ SDL3__WindowFromEvent_(SDL3__Event_ event_, int *ok_)
{
	SDL_Window *window_;

	if (event_ == NULL || event_->type_ == 0) {
		setOk_(ok_, 0);
		return NULL;
	}
	window_ = SDL_GetWindowFromID((SDL_WindowID) event_->windowID_);
	if (window_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(window_, SDL3__ObjectWindow_, 0);
}

void SDL3__RenderOutputSize_(SDL3__Object_ renderer_, OBNC_INTEGER *w_, OBNC_INTEGER *h_, int *ok_)
{
	int width_, height_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderOutputSize(rendererRaw_(renderer_), &width_, &height_)) {
		setOk_(ok_, 0);
		return;
	}
	*w_ = (OBNC_INTEGER) width_;
	*h_ = (OBNC_INTEGER) height_;
	setOk_(ok_, 1);
}

void SDL3__SetRenderTarget_(SDL3__Object_ renderer_, SDL3__Object_ texture_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderTarget(rendererRaw_(renderer_), textureRaw_(texture_)));
}

SDL3__Object_ SDL3__GetRenderTarget_(SDL3__Object_ renderer_)
{
	SDL_Texture *texture_;

	texture_ = SDL_GetRenderTarget(rendererRaw_(renderer_));
	return texture_ == NULL ? NULL : newObject_(texture_, SDL3__ObjectTexture_, 0);
}

void SDL3__RenderClear_(SDL3__Object_ renderer_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_RenderClear(rendererRaw_(renderer_)));
}

void SDL3__RenderPresent_(SDL3__Object_ renderer_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_RenderPresent(rendererRaw_(renderer_)));
}

void SDL3__SetRenderDrawColor_(SDL3__Object_ renderer_, OBNC_INTEGER r_, OBNC_INTEGER g_, OBNC_INTEGER b_, OBNC_INTEGER a_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderDrawColor(rendererRaw_(renderer_), (Uint8) r_, (Uint8) g_, (Uint8) b_, (Uint8) a_));
}

void SDL3__SetRenderDrawColorFloat_(SDL3__Object_ renderer_, OBNC_REAL r_, OBNC_REAL g_, OBNC_REAL b_, OBNC_REAL a_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderDrawColorFloat(rendererRaw_(renderer_), (float) r_, (float) g_, (float) b_, (float) a_));
}

void SDL3__SetRenderDrawBlendMode_(SDL3__Object_ renderer_, OBNC_INTEGER mode_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderDrawBlendMode(rendererRaw_(renderer_), (SDL_BlendMode) mode_));
}

void SDL3__GetRenderDrawBlendMode_(SDL3__Object_ renderer_, OBNC_INTEGER *mode_, int *ok_)
{
	SDL_BlendMode nativeMode_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderDrawBlendMode(rendererRaw_(renderer_), &nativeMode_)) {
		setOk_(ok_, 0);
		return;
	}
	*mode_ = (OBNC_INTEGER) nativeMode_;
	setOk_(ok_, 1);
}

void SDL3__SetRenderClipRect_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, OBNC_REAL w_, OBNC_REAL h_, int enabled_, int *ok_)
{
	SDL_Rect rect_;

	rect_.x = (int) x_;
	rect_.y = (int) y_;
	rect_.w = (int) w_;
	rect_.h = (int) h_;
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderClipRect(rendererRaw_(renderer_), enabled_ ? &rect_ : NULL));
}

void SDL3__GetRenderClipRect_(SDL3__Object_ renderer_, OBNC_REAL *x_, OBNC_REAL *y_, OBNC_REAL *w_, OBNC_REAL *h_, int *enabled_, int *ok_)
{
	SDL_Rect rect_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderClipRect(rendererRaw_(renderer_), &rect_)) {
		setOk_(ok_, 0);
		return;
	}
	*x_ = (OBNC_REAL) rect_.x;
	*y_ = (OBNC_REAL) rect_.y;
	*w_ = (OBNC_REAL) rect_.w;
	*h_ = (OBNC_REAL) rect_.h;
	*enabled_ = SDL_RenderClipEnabled(rendererRaw_(renderer_)) ? 1 : 0;
	setOk_(ok_, 1);
}

int SDL3__RenderClipEnabled_(SDL3__Object_ renderer_)
{
	return rendererRaw_(renderer_) != NULL && SDL_RenderClipEnabled(rendererRaw_(renderer_));
}

void SDL3__SetRenderScale_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderScale(rendererRaw_(renderer_), (float) x_, (float) y_));
}

void SDL3__GetRenderScale_(SDL3__Object_ renderer_, OBNC_REAL *x_, OBNC_REAL *y_, int *ok_)
{
	float scaleX_, scaleY_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderScale(rendererRaw_(renderer_), &scaleX_, &scaleY_)) {
		setOk_(ok_, 0);
		return;
	}
	*x_ = (OBNC_REAL) scaleX_;
	*y_ = (OBNC_REAL) scaleY_;
	setOk_(ok_, 1);
}

void SDL3__RenderPoint_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_RenderPoint(rendererRaw_(renderer_), (float) x_, (float) y_));
}

void SDL3__RenderLine_(SDL3__Object_ renderer_, OBNC_REAL x1_, OBNC_REAL y1_, OBNC_REAL x2_, OBNC_REAL y2_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_RenderLine(rendererRaw_(renderer_), (float) x1_, (float) y1_, (float) x2_, (float) y2_));
}

void SDL3__RenderRect_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, OBNC_REAL w_, OBNC_REAL h_, int *ok_)
{
	SDL_FRect rect_;

	rect_.x = (float) x_;
	rect_.y = (float) y_;
	rect_.w = (float) w_;
	rect_.h = (float) h_;
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_RenderRect(rendererRaw_(renderer_), &rect_));
}

void SDL3__RenderFillRect_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, OBNC_REAL w_, OBNC_REAL h_, int *ok_)
{
	SDL_FRect rect_;

	rect_.x = (float) x_;
	rect_.y = (float) y_;
	rect_.w = (float) w_;
	rect_.h = (float) h_;
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_RenderFillRect(rendererRaw_(renderer_), &rect_));
}

void SDL3__RenderDebugText_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, const char text_[], OBNC_INTEGER text_len, int *ok_)
{
	char *copy_;
	int result_;

	copy_ = copyOberonString_(text_, text_len);
	if (rendererRaw_(renderer_) == NULL || copy_ == NULL) {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return;
	}
	result_ = SDL_RenderDebugText(rendererRaw_(renderer_), (float) x_, (float) y_, copy_) ? 1 : 0;
	SDL_free(copy_);
	setOk_(ok_, result_);
}

void SDL3__RenderGeometryRaw_(SDL3__Object_ renderer_, SDL3__Object_ texture_, OBNC_REAL vertices_[], OBNC_INTEGER vertices_len, OBNC_INTEGER numVertices_, OBNC_INTEGER vertexStride_, OBNC_INTEGER indices_[], OBNC_INTEGER indices_len, OBNC_INTEGER numIndices_, OBNC_INTEGER indexSize_, int *ok_)
{
	const void *indexPtr_;
	float *packedVertices_ = NULL;
	unsigned short *packedIndices16_ = NULL;
	unsigned char *packedIndices8_ = NULL;
	int strideBytes_, strideReals_, i_, j_;

	if (rendererRaw_(renderer_) == NULL || numVertices_ < 0 || numIndices_ < 0 ||
	    indexSize_ < 1 || indexSize_ > 4) {
		SDL_SetError("Invalid geometry parameters");
		setOk_(ok_, 0);
		return;
	}
	if (numIndices_ > 0 && indexSize_ == 2) {
		packedIndices16_ = (unsigned short *) SDL_malloc((size_t) numIndices_ * sizeof(unsigned short));
		if (packedIndices16_ == NULL) {
			setOk_(ok_, 0);
			return;
		}
		for (i_ = 0; i_ < (int) numIndices_; i_++) {
			packedIndices16_[i_] = (unsigned short) indices_[i_];
		}
		indexPtr_ = packedIndices16_;
	} else if (numIndices_ > 0 && indexSize_ == 1) {
		packedIndices8_ = (unsigned char *) SDL_malloc((size_t) numIndices_);
		if (packedIndices8_ == NULL) {
			setOk_(ok_, 0);
			return;
		}
		for (i_ = 0; i_ < (int) numIndices_; i_++) {
			packedIndices8_[i_] = (unsigned char) indices_[i_];
		}
		indexPtr_ = packedIndices8_;
	} else {
		indexPtr_ = numIndices_ == 0 ? NULL : (const void *) indices_;
	}
	if (numVertices_ == 0) {
		setOk_(ok_, SDL_RenderGeometryRaw(rendererRaw_(renderer_), textureRaw_(texture_),
			NULL, 0, NULL, 0, NULL, 0, 0,
			indexPtr_, (int) numIndices_, (int) indexSize_));
		SDL_free(packedIndices16_);
		SDL_free(packedIndices8_);
		return;
	}
	strideBytes_ = vertexStride_ == 0 ? (int) sizeof(OBNC_REAL) * 8 : (int) vertexStride_;
	if (strideBytes_ < (int) sizeof(OBNC_REAL) * 8 || strideBytes_ % (int) sizeof(OBNC_REAL) != 0) {
		SDL_SetError("Invalid vertex stride");
		setOk_(ok_, 0);
		SDL_free(packedIndices16_);
		SDL_free(packedIndices8_);
		return;
	}
	strideReals_ = strideBytes_ / (int) sizeof(OBNC_REAL);
	if (((int) numVertices_ - 1) * strideReals_ + 8 > (int) vertices_len) {
		SDL_SetError("Insufficient vertex data");
		setOk_(ok_, 0);
		SDL_free(packedIndices16_);
		SDL_free(packedIndices8_);
		return;
	}
	if ((int) numIndices_ > (int) indices_len) {
		SDL_SetError("Insufficient index data");
		setOk_(ok_, 0);
		SDL_free(packedIndices16_);
		SDL_free(packedIndices8_);
		return;
	}
	packedVertices_ = (float *) SDL_malloc((size_t) numVertices_ * sizeof(float) * 8);
	if (packedVertices_ == NULL) {
		setOk_(ok_, 0);
		SDL_free(packedIndices16_);
		SDL_free(packedIndices8_);
		return;
	}
	for (i_ = 0; i_ < (int) numVertices_; i_++) {
		for (j_ = 0; j_ < 8; j_++) {
			packedVertices_[i_ * 8 + j_] = (float) vertices_[i_ * strideReals_ + j_];
		}
	}
	setOk_(ok_, SDL_RenderGeometryRaw(
		rendererRaw_(renderer_), textureRaw_(texture_),
		packedVertices_, (int) sizeof(float) * 8,
		(const SDL_FColor *) (packedVertices_ + 4), (int) sizeof(float) * 8,
		packedVertices_ + 2, (int) sizeof(float) * 8,
		(int) numVertices_,
		indexPtr_,
		(int) numIndices_, (int) indexSize_));
	SDL_free(packedVertices_);
	SDL_free(packedIndices16_);
	SDL_free(packedIndices8_);
}

SDL3__Object_ SDL3__NewTexture_(SDL3__Object_ renderer_, OBNC_INTEGER format_, OBNC_INTEGER access_, OBNC_INTEGER w_, OBNC_INTEGER h_, int *ok_)
{
	SDL_Texture *texture_;

	if (rendererRaw_(renderer_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	texture_ = SDL_CreateTexture(rendererRaw_(renderer_), (SDL_PixelFormat) format_, (SDL_TextureAccess) access_, (int) w_, (int) h_);
	if (texture_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(texture_, SDL3__ObjectTexture_, 1);
}

SDL3__Object_ SDL3__NewTextureFromSurface_(SDL3__Object_ renderer_, SDL3__Object_ surface_, int *ok_)
{
	SDL_Texture *texture_;

	if (rendererRaw_(renderer_) == NULL || surfaceRaw_(surface_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	texture_ = SDL_CreateTextureFromSurface(rendererRaw_(renderer_), surfaceRaw_(surface_));
	if (texture_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(texture_, SDL3__ObjectTexture_, 1);
}

void SDL3__UpdateTexture_(SDL3__Object_ texture_, OBNC_INTEGER x_, OBNC_INTEGER y_, OBNC_INTEGER w_, OBNC_INTEGER h_, char pixels_[], OBNC_INTEGER pixels_len, OBNC_INTEGER pitch_, int *ok_)
{
	SDL_Rect rect_;

	(void) pixels_len;
	if (textureRaw_(texture_) == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (w_ == 0 && h_ == 0) {
		setOk_(ok_, SDL_UpdateTexture(textureRaw_(texture_), NULL, pixels_, (int) pitch_));
		return;
	}
	rect_.x = (int) x_;
	rect_.y = (int) y_;
	rect_.w = (int) w_;
	rect_.h = (int) h_;
	setOk_(ok_, SDL_UpdateTexture(textureRaw_(texture_), &rect_, pixels_, (int) pitch_));
}

void SDL3__LockTextureToSurface_(SDL3__Object_ texture_, OBNC_INTEGER x_, OBNC_INTEGER y_, OBNC_INTEGER w_, OBNC_INTEGER h_, SDL3__Object_ *surface_, int *ok_)
{
	SDL_Surface *nativeSurface_;
	SDL_Rect rect_;

	*surface_ = NULL;
	if (textureRaw_(texture_) == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (w_ == 0 && h_ == 0) {
		if (! SDL_LockTextureToSurface(textureRaw_(texture_), NULL, &nativeSurface_)) {
			setOk_(ok_, 0);
			return;
		}
	} else {
		rect_.x = (int) x_;
		rect_.y = (int) y_;
		rect_.w = (int) w_;
		rect_.h = (int) h_;
		if (! SDL_LockTextureToSurface(textureRaw_(texture_), &rect_, &nativeSurface_)) {
			setOk_(ok_, 0);
			return;
		}
	}
	*surface_ = newObject_(nativeSurface_, SDL3__ObjectSurface_, 0);
	if (*surface_ == NULL) {
		SDL_UnlockTexture(textureRaw_(texture_));
		setOk_(ok_, 0);
		return;
	}
	setOk_(ok_, 1);
}

void SDL3__UnlockTexture_(SDL3__Object_ texture_)
{
	if (textureRaw_(texture_) != NULL) {
		SDL_UnlockTexture(textureRaw_(texture_));
	}
}

void SDL3__SetTextureBlendMode_(SDL3__Object_ texture_, OBNC_INTEGER mode_, int *ok_)
{
	setOk_(ok_, textureRaw_(texture_) != NULL && SDL_SetTextureBlendMode(textureRaw_(texture_), (SDL_BlendMode) mode_));
}

void SDL3__GetTextureBlendMode_(SDL3__Object_ texture_, OBNC_INTEGER *mode_, int *ok_)
{
	SDL_BlendMode nativeMode_;

	if (textureRaw_(texture_) == NULL || ! SDL_GetTextureBlendMode(textureRaw_(texture_), &nativeMode_)) {
		setOk_(ok_, 0);
		return;
	}
	*mode_ = (OBNC_INTEGER) nativeMode_;
	setOk_(ok_, 1);
}

void SDL3__SetTextureScaleMode_(SDL3__Object_ texture_, OBNC_INTEGER mode_, int *ok_)
{
	setOk_(ok_, textureRaw_(texture_) != NULL && SDL_SetTextureScaleMode(textureRaw_(texture_), (SDL_ScaleMode) mode_));
}

void SDL3__GetTextureScaleMode_(SDL3__Object_ texture_, OBNC_INTEGER *mode_, int *ok_)
{
	SDL_ScaleMode nativeMode_;

	if (textureRaw_(texture_) == NULL || ! SDL_GetTextureScaleMode(textureRaw_(texture_), &nativeMode_)) {
		setOk_(ok_, 0);
		return;
	}
	*mode_ = (OBNC_INTEGER) nativeMode_;
	setOk_(ok_, 1);
}

SDL3__Object_ SDL3__NewSurface_(OBNC_INTEGER w_, OBNC_INTEGER h_, OBNC_INTEGER format_, int *ok_)
{
	SDL_Surface *surface_;

	surface_ = SDL_CreateSurface((int) w_, (int) h_, (SDL_PixelFormat) format_);
	if (surface_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(surface_, SDL3__ObjectSurface_, 1);
}

SDL3__Object_ SDL3__NewSurfaceFrom_(OBNC_INTEGER w_, OBNC_INTEGER h_, OBNC_INTEGER format_, SDL3__Handle_ pixels_, OBNC_INTEGER pitch_, int *ok_)
{
	SDL_Surface *surface_;

	if (pixels_ == NULL || handleHeap_(pixels_)->native == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	surface_ = SDL_CreateSurfaceFrom((int) w_, (int) h_, (SDL_PixelFormat) format_, handleHeap_(pixels_)->native, (int) pitch_);
	if (surface_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(surface_, SDL3__ObjectSurface_, 1);
}

void SDL3__LockSurface_(SDL3__Object_ surface_, SDL3__Handle_ *pixels_, OBNC_INTEGER *pitch_, int *ok_)
{
	SDL_Surface *native_;
	HandleHeap_ *heap_;

	*pixels_ = NULL;
	if (surfaceRaw_(surface_) == NULL || ! SDL_LockSurface(surfaceRaw_(surface_))) {
		setOk_(ok_, 0);
		return;
	}
	native_ = surfaceRaw_(surface_);
	heap_ = (HandleHeap_ *) OBNC_Allocate(sizeof *heap_, OBNC_REGULAR_ALLOC);
	if (heap_ == NULL) {
		SDL_UnlockSurface(native_);
		setOk_(ok_, 0);
		return;
	}
	memset(heap_, 0, sizeof *heap_);
	heap_->td = &SDL3__HandleDesc_td;
	heap_->native = native_->pixels;
	*pixels_ = &heap_->fields;
	*pitch_ = (OBNC_INTEGER) native_->pitch;
	setOk_(ok_, 1);
}

void SDL3__UnlockSurface_(SDL3__Object_ surface_)
{
	if (surfaceRaw_(surface_) != NULL) {
		SDL_UnlockSurface(surfaceRaw_(surface_));
	}
}

OBNC_INTEGER SDL3__SurfaceWidth_(SDL3__Object_ surface_)
{
	return surfaceRaw_(surface_) == NULL ? 0 : (OBNC_INTEGER) surfaceRaw_(surface_)->w;
}

OBNC_INTEGER SDL3__SurfaceHeight_(SDL3__Object_ surface_)
{
	return surfaceRaw_(surface_) == NULL ? 0 : (OBNC_INTEGER) surfaceRaw_(surface_)->h;
}

OBNC_INTEGER SDL3__SurfacePitch_(SDL3__Object_ surface_)
{
	return surfaceRaw_(surface_) == NULL ? 0 : (OBNC_INTEGER) surfaceRaw_(surface_)->pitch;
}

OBNC_INTEGER SDL3__SurfaceFormat_(SDL3__Object_ surface_)
{
	return surfaceRaw_(surface_) == NULL ? 0 : (OBNC_INTEGER) surfaceRaw_(surface_)->format;
}

SDL3__Object_ SDL3__ConvertSurface_(SDL3__Object_ surface_, OBNC_INTEGER format_, int *ok_)
{
	SDL_Surface *converted_;

	if (surfaceRaw_(surface_) == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	converted_ = SDL_ConvertSurface(surfaceRaw_(surface_), (SDL_PixelFormat) format_);
	if (converted_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return newObject_(converted_, SDL3__ObjectSurface_, 1);
}

void SDL3__FlipSurface_(SDL3__Object_ surface_, OBNC_INTEGER flip_, int *ok_)
{
	setOk_(ok_, surfaceRaw_(surface_) != NULL && SDL_FlipSurface(surfaceRaw_(surface_), (SDL_FlipMode) flip_));
}

void SDL3__SetSurfaceBlendMode_(SDL3__Object_ surface_, OBNC_INTEGER mode_, int *ok_)
{
	setOk_(ok_, surfaceRaw_(surface_) != NULL && SDL_SetSurfaceBlendMode(surfaceRaw_(surface_), (SDL_BlendMode) mode_));
}

void SDL3__GetSurfaceBlendMode_(SDL3__Object_ surface_, OBNC_INTEGER *mode_, int *ok_)
{
	SDL_BlendMode nativeMode_;

	if (surfaceRaw_(surface_) == NULL || ! SDL_GetSurfaceBlendMode(surfaceRaw_(surface_), &nativeMode_)) {
		setOk_(ok_, 0);
		return;
	}
	*mode_ = (OBNC_INTEGER) nativeMode_;
	setOk_(ok_, 1);
}

OBNC_INTEGER SDL3__MapSurfaceRGBA_(SDL3__Object_ surface_, OBNC_INTEGER r_, OBNC_INTEGER g_, OBNC_INTEGER b_, OBNC_INTEGER a_)
{
	return surfaceRaw_(surface_) == NULL ? 0 : (OBNC_INTEGER) SDL_MapSurfaceRGBA(surfaceRaw_(surface_), (Uint8) r_, (Uint8) g_, (Uint8) b_, (Uint8) a_);
}

OBNC_INTEGER SDL3__MapSurfaceRGB_(SDL3__Object_ surface_, OBNC_INTEGER r_, OBNC_INTEGER g_, OBNC_INTEGER b_)
{
	return surfaceRaw_(surface_) == NULL ? 0 : (OBNC_INTEGER) SDL_MapSurfaceRGB(surfaceRaw_(surface_), (Uint8) r_, (Uint8) g_, (Uint8) b_);
}

void SDL3__SetPixels_(SDL3__Handle_ pixels_, OBNC_INTEGER offset_, OBNC_INTEGER r_, OBNC_INTEGER g_, OBNC_INTEGER b_, OBNC_INTEGER a_, int *ok_)
{
	unsigned char *nativePixels_;

	if (pixels_ == NULL || handleHeap_(pixels_)->native == NULL || offset_ < 0) {
		setOk_(ok_, 0);
		return;
	}
	nativePixels_ = (unsigned char *) handleHeap_(pixels_)->native;
	nativePixels_[offset_ + 0] = (unsigned char) r_;
	nativePixels_[offset_ + 1] = (unsigned char) g_;
	nativePixels_[offset_ + 2] = (unsigned char) b_;
	nativePixels_[offset_ + 3] = (unsigned char) a_;
	setOk_(ok_, 1);
}

void SDL3__GetPixels_(SDL3__Handle_ pixels_, OBNC_INTEGER offset_, OBNC_INTEGER *r_, OBNC_INTEGER *g_, OBNC_INTEGER *b_, OBNC_INTEGER *a_, int *ok_)
{
	unsigned char *nativePixels_;

	if (pixels_ == NULL || handleHeap_(pixels_)->native == NULL || offset_ < 0) {
		setOk_(ok_, 0);
		return;
	}
	nativePixels_ = (unsigned char *) handleHeap_(pixels_)->native;
	*r_ = nativePixels_[offset_ + 0];
	*g_ = nativePixels_[offset_ + 1];
	*b_ = nativePixels_[offset_ + 2];
	*a_ = nativePixels_[offset_ + 3];
	setOk_(ok_, 1);
}

void SDL3__PollEvent_(SDL3__Event_ *event_)
{
	SDL_Event native_;
	int polled_;

	*event_ = NULL;
	memset(&native_, 0, sizeof native_);
	polled_ = pollNative_(&native_);
	if (polled_ == 1) {
		struct SDL3__EventDesc_Heap *heap_ = newEventHeap_();
		if (heap_ != NULL) {
			fillEvent_(&heap_->fields, &native_);
			*event_ = &heap_->fields;
		}
	}
}

void SDL3__WaitEvent_(SDL3__Event_ *event_)
{
	SDL_Event native_;

	*event_ = NULL;
	memset(&native_, 0, sizeof native_);
	if (SDL_WaitEvent(&native_)) {
		struct SDL3__EventDesc_Heap *heap_ = newEventHeap_();
		if (heap_ != NULL) {
			fillEvent_(&heap_->fields, &native_);
			*event_ = &heap_->fields;
		}
	}
}

void SDL3__PushEvent_(SDL3__Event_ event_, int *ok_)
{
	SDL_Event native_;

	if (event_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	memset(&native_, 0, sizeof native_);
	native_.type = (Uint32) event_->type_;
	switch (native_.type) {
	case SDL_EVENT_KEY_DOWN:
	case SDL_EVENT_KEY_UP:
		native_.key.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		native_.key.windowID = (SDL_WindowID) event_->windowID_;
		native_.key.key = (SDL_Keycode) event_->key_;
		native_.key.scancode = (SDL_Scancode) event_->scancode_;
		native_.key.mod = (SDL_Keymod) event_->modifiers_;
		native_.key.down = event_->down_ != 0;
		native_.key.repeat = event_->repeat_ != 0;
		break;
	case SDL_EVENT_TEXT_INPUT:
		native_.text.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		native_.text.windowID = (SDL_WindowID) event_->windowID_;
		native_.text.text = event_->text_;
		break;
	case SDL_EVENT_MOUSE_MOTION:
		native_.motion.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		native_.motion.windowID = (SDL_WindowID) event_->windowID_;
		native_.motion.x = (float) event_->x_;
		native_.motion.y = (float) event_->y_;
		native_.motion.xrel = (float) event_->xrel_;
		native_.motion.yrel = (float) event_->yrel_;
		break;
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
	case SDL_EVENT_MOUSE_BUTTON_UP:
		native_.button.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		native_.button.windowID = (SDL_WindowID) event_->windowID_;
		native_.button.x = (float) event_->x_;
		native_.button.y = (float) event_->y_;
		native_.button.button = (Uint8) event_->button_;
		native_.button.clicks = (Uint8) event_->clicks_;
		native_.button.down = event_->down_ != 0;
		break;
	case SDL_EVENT_MOUSE_WHEEL:
		native_.wheel.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		native_.wheel.windowID = (SDL_WindowID) event_->windowID_;
		native_.wheel.x = (float) event_->x_;
		native_.wheel.y = (float) event_->y_;
		native_.wheel.direction = (SDL_MouseWheelDirection) event_->direction_;
		break;
	case SDL_EVENT_WINDOW_RESIZED:
	case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
	case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
	case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
		native_.window.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		native_.window.windowID = (SDL_WindowID) event_->windowID_;
		native_.window.data1 = (Sint32) event_->data1_;
		native_.window.data2 = (Sint32) event_->data2_;
		break;
	default:
		native_.common.timestamp = (Uint64) event_->timestampMs_ * 1000000ULL;
		break;
	}
	setOk_(ok_, SDL_PushEvent(&native_));
}

void SDL3__FlushEvents_(void)
{
	SDL_Event native_;
	while (pollNative_(&native_)) {
	}
}

OBNC_INTEGER SDL3__GetTicks_(void)
{
	return (OBNC_INTEGER) SDL_GetTicks();
}

void SDL3__Delay_(OBNC_INTEGER ms_)
{
	if (ms_ > 0) {
		SDL_Delay((Uint32) ms_);
	}
}

void SDL3__ClipboardText_(char buffer_[], OBNC_INTEGER buffer_len, int *ok_)
{
	char *text_;
	size_t i_;

	if (buffer_len <= 0) {
		setOk_(ok_, 0);
		return;
	}
	text_ = SDL_GetClipboardText();
	if (text_ == NULL) {
		buffer_[0] = '\0';
		setOk_(ok_, 0);
		return;
	}
	for (i_ = 0; i_ + 1 < (size_t) buffer_len && text_[i_] != '\0'; i_++) {
		buffer_[i_] = text_[i_];
	}
	buffer_[i_] = '\0';
	SDL_free(text_);
	setOk_(ok_, 1);
}

void SDL3__SetClipboardText_(const char text_[], OBNC_INTEGER text_len, int *ok_)
{
	char *copy_;

	copy_ = copyOberonString_(text_, text_len);
	if (copy_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	setOk_(ok_, SDL_SetClipboardText(copy_));
	SDL_free(copy_);
}

SDL3__Handle_ SDL3__RawHandle_(SDL3__Object_ object_)
{
	if (object_ == NULL || object_->released_) {
		return NULL;
	}
	return newHandle_(objectHeap_(object_)->native);
}

void *SDL3RawObject(SDL3__Object_ object_)
{
	ObjectHeap_ *heap_;

	if (object_ == NULL || object_->released_) {
		return NULL;
	}
	heap_ = objectHeap_(object_);
	return heap_->native;
}

void *SDL3RawHandle(SDL3__Handle_ handle_)
{
	if (handle_ == NULL) {
		return NULL;
	}
	return handleHeap_(handle_)->proc != NULL ? NULL : handleHeap_(handle_)->native;
}

int SDL3RawObjectInfo(SDL3__Object_ object_, struct SDL3ObjectInterop *info_)
{
	ObjectHeap_ *heap_;

	if (object_ == NULL || object_->released_ || info_ == NULL) {
		return 0;
	}
	heap_ = objectHeap_(object_);
	info_->native = heap_->native;
	info_->kind = (int) object_->kind_;
	return 1;
}

void *SDL3RawGLContext(SDL3__Object_ context_)
{
	return (void *) glContextRaw_(context_);
}

void *SDL3RawCurrentGLContext(void)
{
	return (void *) SDL_GL_GetCurrentContext();
}

SDL_FunctionPointer SDL3RawFunction(SDL3__Handle_ handle_)
{
	HandleHeap_ *heap_;

	if (handle_ == NULL) {
		return NULL;
	}
	heap_ = handleHeap_(handle_);
	if (heap_->proc == NULL) {
		return NULL;
	}
	return heap_->proc;
}

void SDL3__SetRenderLogicalPresentation_(SDL3__Object_ renderer_, OBNC_INTEGER w_, OBNC_INTEGER h_, OBNC_INTEGER mode_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderLogicalPresentation(rendererRaw_(renderer_), (int) w_, (int) h_, (SDL_RendererLogicalPresentation) mode_));
}

void SDL3__GetRenderLogicalPresentation_(SDL3__Object_ renderer_, OBNC_INTEGER *w_, OBNC_INTEGER *h_, OBNC_INTEGER *mode_, int *ok_)
{
	int width_, height_;
	SDL_RendererLogicalPresentation nativeMode_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderLogicalPresentation(rendererRaw_(renderer_), &width_, &height_, &nativeMode_)) {
		setOk_(ok_, 0);
		return;
	}
	*w_ = (OBNC_INTEGER) width_;
	*h_ = (OBNC_INTEGER) height_;
	*mode_ = (OBNC_INTEGER) nativeMode_;
	setOk_(ok_, 1);
}

void SDL3__RenderTexture_(SDL3__Object_ renderer_, SDL3__Object_ texture_, OBNC_REAL srcX_, OBNC_REAL srcY_, OBNC_REAL srcW_, OBNC_REAL srcH_, int srcEnabled_, OBNC_REAL dstX_, OBNC_REAL dstY_, OBNC_REAL dstW_, OBNC_REAL dstH_, int dstEnabled_, int *ok_)
{
	SDL_FRect src_, dst_;

	src_.x = (float) srcX_;
	src_.y = (float) srcY_;
	src_.w = (float) srcW_;
	src_.h = (float) srcH_;
	dst_.x = (float) dstX_;
	dst_.y = (float) dstY_;
	dst_.w = (float) dstW_;
	dst_.h = (float) dstH_;
	setOk_(ok_, rendererRaw_(renderer_) != NULL && textureRaw_(texture_) != NULL &&
	       SDL_RenderTexture(rendererRaw_(renderer_), textureRaw_(texture_), srcEnabled_ ? &src_ : NULL, dstEnabled_ ? &dst_ : NULL));
}

void SDL3__SetRenderVSync_(SDL3__Object_ renderer_, OBNC_INTEGER vsync_, int *ok_)
{
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderVSync(rendererRaw_(renderer_), (int) vsync_));
}

void SDL3__GetRenderVSync_(SDL3__Object_ renderer_, OBNC_INTEGER *vsync_, int *ok_)
{
	int nativeVsync_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderVSync(rendererRaw_(renderer_), &nativeVsync_)) {
		setOk_(ok_, 0);
		return;
	}
	*vsync_ = (OBNC_INTEGER) nativeVsync_;
	setOk_(ok_, 1);
}

void SDL3__ConvertEventToRenderCoordinates_(SDL3__Object_ renderer_, SDL3__Event_ event_, int *ok_)
{
	SDL_Event native_;

	if (rendererRaw_(renderer_) == NULL || event_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	memset(&native_, 0, sizeof native_);
	native_.type = (Uint32) event_->type_;
	switch (native_.type) {
	case SDL_EVENT_MOUSE_MOTION:
		native_.motion.windowID = (SDL_WindowID) event_->windowID_;
		native_.motion.x = (float) event_->x_;
		native_.motion.y = (float) event_->y_;
		native_.motion.xrel = (float) event_->xrel_;
		native_.motion.yrel = (float) event_->yrel_;
		break;
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
	case SDL_EVENT_MOUSE_BUTTON_UP:
		native_.button.windowID = (SDL_WindowID) event_->windowID_;
		native_.button.x = (float) event_->x_;
		native_.button.y = (float) event_->y_;
		native_.button.button = (Uint8) event_->button_;
		native_.button.clicks = (Uint8) event_->clicks_;
		native_.button.down = event_->down_ != 0;
		break;
	default:
		setOk_(ok_, 0);
		return;
	}
	if (! SDL_ConvertEventToRenderCoordinates(rendererRaw_(renderer_), &native_)) {
		setOk_(ok_, 0);
		return;
	}
	if (native_.type == SDL_EVENT_MOUSE_MOTION) {
		event_->x_ = (OBNC_REAL) native_.motion.x;
		event_->y_ = (OBNC_REAL) native_.motion.y;
		event_->xrel_ = (OBNC_REAL) native_.motion.xrel;
		event_->yrel_ = (OBNC_REAL) native_.motion.yrel;
	} else {
		event_->x_ = (OBNC_REAL) native_.button.x;
		event_->y_ = (OBNC_REAL) native_.button.y;
	}
	setOk_(ok_, 1);
}

void SDL3__StartTextInput_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_StartTextInput(windowRaw_(window_)));
}

void SDL3__StopTextInput_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_StopTextInput(windowRaw_(window_)));
}

int SDL3__TextInputActive_(SDL3__Object_ window_)
{
	return windowRaw_(window_) != NULL && SDL_TextInputActive(windowRaw_(window_));
}

void SDL3__SetTextInputArea_(SDL3__Object_ window_, OBNC_INTEGER x_, OBNC_INTEGER y_, OBNC_INTEGER w_, OBNC_INTEGER h_, OBNC_INTEGER cursor_, int *ok_)
{
	SDL_Rect rect_;

	rect_.x = (int) x_;
	rect_.y = (int) y_;
	rect_.w = (int) w_;
	rect_.h = (int) h_;
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_SetTextInputArea(windowRaw_(window_), &rect_, (int) cursor_));
}

void SDL3__SetGLAttribute_(OBNC_INTEGER attr_, OBNC_INTEGER value_, int *ok_)
{
	setOk_(ok_, SDL_GL_SetAttribute((SDL_GLAttr) attr_, (int) value_));
}

void SDL3__GetGLAttribute_(OBNC_INTEGER attr_, OBNC_INTEGER *value_, int *ok_)
{
	int nativeValue_;

	if (! SDL_GL_GetAttribute((SDL_GLAttr) attr_, &nativeValue_)) {
		setOk_(ok_, 0);
		return;
	}
	*value_ = (OBNC_INTEGER) nativeValue_;
	setOk_(ok_, 1);
}

void SDL3__ResetGLAttributes_(void)
{
	SDL_GL_ResetAttributes();
}

SDL3__Object_ SDL3__NewGLContext_(SDL3__Object_ window_, int *ok_)
{
	SDL_GLContext native_;
	SDL3__Object_ object_;

	if (windowRaw_(window_) == NULL || (SDL_GetWindowFlags(windowRaw_(window_)) & SDL_WINDOW_OPENGL) == 0) {
		setOk_(ok_, 0);
		return NULL;
	}
	native_ = SDL_GL_CreateContext(windowRaw_(window_));
	if (native_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	object_ = newObject_(native_, SDL3__ObjectGLContext_, 1);
	if (object_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return object_;
}

void SDL3__MakeGLCurrent_(SDL3__Object_ window_, SDL3__Object_ context_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && glContextRaw_(context_) != NULL &&
	       SDL_GL_MakeCurrent(windowRaw_(window_), glContextRaw_(context_)));
}

void SDL3__MakeGLWindowCurrent_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_GL_MakeCurrent(windowRaw_(window_), NULL));
}

void SDL3__DestroyGLContext_(SDL3__Object_ context_)
{
	SDL_GLContext native_;

	if (context_ == NULL || context_->released_ ||
	    context_->kind_ != SDL3__ObjectGLContext_) {
		return;
	}
	native_ = glContextRaw_(context_);
	if (native_ != NULL) {
		if (SDL_GL_GetCurrentContext() == native_) {
			SDL_GL_MakeCurrent(NULL, NULL);
		}
		SDL_GL_DestroyContext(native_);
	}
	objectHeap_(context_)->native = NULL;
	context_->released_ = 1;
}

void SDL3__SetGLSwapInterval_(OBNC_INTEGER interval_, int *ok_)
{
	setOk_(ok_, SDL_GL_SetSwapInterval((int) interval_));
}

void SDL3__GetGLSwapInterval_(OBNC_INTEGER *interval_, int *ok_)
{
	int nativeInterval_;

	if (! SDL_GL_GetSwapInterval(&nativeInterval_)) {
		setOk_(ok_, 0);
		return;
	}
	*interval_ = (OBNC_INTEGER) nativeInterval_;
	setOk_(ok_, 1);
}

void SDL3__SwapGLWindow_(SDL3__Object_ window_, int *ok_)
{
	setOk_(ok_, windowRaw_(window_) != NULL && SDL_GL_SwapWindow(windowRaw_(window_)));
}

SDL3__Handle_ SDL3__GetGLProcAddress_(const char name_[], OBNC_INTEGER name_len, int *ok_)
{
	char *copy_;
	SDL_FunctionPointer proc_;
	SDL3__Handle_ handle_;

	copy_ = copyOberonString_(name_, name_len);
	if (copy_ == NULL || copy_[0] == '\0') {
		SDL_free(copy_);
		setOk_(ok_, 0);
		return NULL;
	}
	proc_ = SDL_GL_GetProcAddress(copy_);
	SDL_free(copy_);
	if (proc_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	handle_ = newProcHandle_(proc_);
	if (handle_ == NULL) {
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return handle_;
}

void SDL3__ShowCursor_(void)
{
	SDL_ShowCursor();
}

void SDL3__HideCursor_(void)
{
	SDL_HideCursor();
}

void SDL3RawSetObject(SDL3__Object_ object_, void *native_, int kind_, int owned_)
{
	ObjectHeap_ *heap_;

	if (object_ == NULL) {
		return;
	}
	heap_ = objectHeap_(object_);
	if (object_->own_ && ! object_->released_) {
		destroyObjectNative_(heap_);
	}
	heap_->native = native_;
	heap_->destroy = NULL;
	object_->kind_ = kind_;
	object_->own_ = owned_ ? 1 : 0;
	object_->released_ = native_ == NULL ? 1 : 0;
}

SDL3__Object_ SDL3RawCreateObject(void *native_, int kind_, int owned_)
{
	return newObject_(native_, kind_, owned_);
}

SDL3__Object_ SDL3RawCreateObjectWithDestructor(void *native_, int kind_, int owned_, void (*destroy_)(void *))
{
	SDL3__Object_ result_;

	result_ = newObject_(native_, kind_, owned_);
	if (result_ != NULL) {
		objectHeap_(result_)->destroy = destroy_;
	}
	return result_;
}

SDL3__Object_ SDL3RawCreateGLContext(void *native_, int owned_)
{
	return newObject_(native_, SDL3__ObjectGLContext_, owned_);
}

void SDL3__TextureSize_(SDL3__Object_ texture_, OBNC_REAL *w_, OBNC_REAL *h_, int *ok_)
{
	float width_, height_;

	if (textureRaw_(texture_) == NULL || ! SDL_GetTextureSize(textureRaw_(texture_), &width_, &height_)) {
		setOk_(ok_, 0);
		return;
	}
	*w_ = (OBNC_REAL) width_;
	*h_ = (OBNC_REAL) height_;
	setOk_(ok_, 1);
}

void SDL3__SetRenderViewport_(SDL3__Object_ renderer_, OBNC_REAL x_, OBNC_REAL y_, OBNC_REAL w_, OBNC_REAL h_, int enabled_, int *ok_)
{
	SDL_Rect rect_;

	rect_.x = (int) x_;
	rect_.y = (int) y_;
	rect_.w = (int) w_;
	rect_.h = (int) h_;
	setOk_(ok_, rendererRaw_(renderer_) != NULL && SDL_SetRenderViewport(rendererRaw_(renderer_), enabled_ ? &rect_ : NULL));
}

void SDL3__GetRenderViewport_(SDL3__Object_ renderer_, OBNC_REAL *x_, OBNC_REAL *y_, OBNC_REAL *w_, OBNC_REAL *h_, int *enabled_, int *ok_)
{
	SDL_Rect rect_;

	if (rendererRaw_(renderer_) == NULL || ! SDL_GetRenderViewport(rendererRaw_(renderer_), &rect_)) {
		setOk_(ok_, 0);
		return;
	}
	*x_ = (OBNC_REAL) rect_.x;
	*y_ = (OBNC_REAL) rect_.y;
	*w_ = (OBNC_REAL) rect_.w;
	*h_ = (OBNC_REAL) rect_.h;
	*enabled_ = SDL_RenderViewportSet(rendererRaw_(renderer_)) ? 1 : 0;
	setOk_(ok_, 1);
}
