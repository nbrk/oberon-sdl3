#define _GNU_SOURCE

#include ".obnc/SDL3Audio.h"

#include <SDL3/SDL.h>
#include "SDL3Interop.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

const int SDL3Audio__Spec_id;
const int *const SDL3Audio__Spec_ids[1] = {&SDL3Audio__Spec_id};
const OBNC_Td SDL3Audio__Spec_td = {SDL3Audio__Spec_ids, 1};

#define STREAM_PUSH_ 0
#define STREAM_VOICE_ 1

typedef struct SoundData_ {
	SDL_AudioSpec spec;
	Uint8 *pcm;
	Uint32 length;
	SDL_AtomicInt refs;
} SoundData_;

typedef struct StreamData_ {
	SDL_AudioStream *stream;
	int kind;
	SoundData_ *sound;
	Uint32 offset;
	Uint64 fed;
	Uint64 pushed;
	int loops;
	int finished;
	int flushed;
} StreamData_;

static void setOk_(int *ok_, int value_)
{
	if (ok_ != NULL) {
		*ok_ = value_ ? 1 : 0;
	}
}

static void setSpec_(SDL3Audio__Spec_ *target_, const SDL_AudioSpec *native_)
{
	if (target_ == NULL) {
		return;
	}
	if (native_ == NULL) {
		target_->format_ = 0;
		target_->channels_ = 0;
		target_->freq_ = 0;
		return;
	}
	target_->format_ = (OBNC_INTEGER) native_->format;
	target_->channels_ = (OBNC_INTEGER) native_->channels;
	target_->freq_ = (OBNC_INTEGER) native_->freq;
}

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

static int specValid_(const SDL_AudioSpec *spec_)
{
	return spec_ != NULL && spec_->format != 0 && spec_->channels > 0 && spec_->freq > 0;
}

static void destroySound_(void *native_)
{
	SoundData_ *sound_;

	sound_ = (SoundData_ *) native_;
	if (sound_ == NULL) {
		return;
	}
	if (SDL_AtomicDecRef(&sound_->refs)) {
		SDL_free(sound_->pcm);
		SDL_free(sound_);
	}
}

static void destroyStream_(void *native_)
{
	StreamData_ *s_;

	s_ = (StreamData_ *) native_;
	if (s_ == NULL) {
		return;
	}
	if (s_->stream != NULL) {
		if (SDL_WasInit(SDL_INIT_AUDIO)) {
			SDL_DestroyAudioStream(s_->stream);
		}
	}
	if (s_->sound != NULL) {
		destroySound_(s_->sound);
	}
	SDL_free(s_);
}

static SoundData_ *soundRaw_(SDL3__Object_ object_)
{
	struct SDL3ObjectInterop info_;

	if (! SDL3RawObjectInfo(object_, &info_) || info_.kind != SDL3__ObjectAudioSound_) {
		return NULL;
	}
	return (SoundData_ *) info_.native;
}

static StreamData_ *streamRaw_(SDL3__Object_ object_)
{
	struct SDL3ObjectInterop info_;

	if (! SDL3RawObjectInfo(object_, &info_) || info_.kind != SDL3__ObjectAudioStream_) {
		return NULL;
	}
	return (StreamData_ *) info_.native;
}

static int soundDurationMs_(const SoundData_ *sound_)
{
	double frame_;

	if (sound_ == NULL) {
		return 0;
	}
	frame_ = (double) SDL_AUDIO_FRAMESIZE(sound_->spec);
	if (frame_ <= 0.0 || sound_->spec.freq <= 0) {
		return 0;
	}
	return (int) (((double) sound_->length / frame_) * 1000.0 / (double) sound_->spec.freq);
}

static void voiceCheckFinished_(StreamData_ *s_)
{
	if (s_ == NULL || s_->kind != STREAM_VOICE_ || s_->loops || s_->finished) {
		return;
	}
	if (s_->sound == NULL || s_->offset < s_->sound->length || ! s_->flushed) {
		return;
	}
	if (SDL_GetAudioStreamAvailable(s_->stream) <= 0 &&
	    SDL_GetAudioStreamQueued(s_->stream) <= 0) {
		s_->finished = 1;
	}
}

static void voiceCallback_(void *userdata_, SDL_AudioStream *stream_, int additional_, int total_)
{
	StreamData_ *s_;
	SoundData_ *sound_;

	(void) total_;
	s_ = (StreamData_ *) userdata_;
	if (s_ == NULL) {
		return;
	}
	sound_ = s_->sound;
	if (sound_ == NULL || sound_->length == 0) {
		return;
	}
	while (additional_ > 0) {
		if (s_->offset >= sound_->length) {
			if (s_->loops) {
				s_->offset = 0;
			} else {
				break;
			}
		}
		{
			Uint32 remaining_, chunk_;

			remaining_ = sound_->length - s_->offset;
			chunk_ = remaining_;
			if ((Uint32) additional_ < chunk_) {
				chunk_ = (Uint32) additional_;
			}
			if (! SDL_PutAudioStreamData(stream_, sound_->pcm + s_->offset, (int) chunk_)) {
				break;
			}
			s_->offset += chunk_;
			s_->fed += (Uint64) chunk_;
			additional_ -= (int) chunk_;
		}
	}
	if (! s_->loops && s_->offset >= sound_->length) {
		if (! s_->flushed) {
			SDL_FlushAudioStream(stream_);
			s_->flushed = 1;
		}
		voiceCheckFinished_(s_);
	}
}

static SDL3__Object_ wrapSound_(const SDL_AudioSpec *spec_, Uint8 *pcm_, Uint32 length_,
                                SDL3Audio__Spec_ *specOut_, int *ok_)
{
	SoundData_ *sound_;
	SDL3__Object_ result_;

	sound_ = (SoundData_ *) SDL_calloc(1, sizeof *sound_);
	if (sound_ == NULL) {
		SDL_free(pcm_);
		setOk_(ok_, 0);
		return NULL;
	}
	sound_->spec = *spec_;
	sound_->pcm = pcm_;
	sound_->length = length_;
	SDL_SetAtomicInt(&sound_->refs, 1);
	result_ = SDL3RawCreateObjectWithDestructor(sound_, SDL3__ObjectAudioSound_, 1, destroySound_);
	if (result_ == NULL) {
		SDL_free(pcm_);
		SDL_free(sound_);
		setOk_(ok_, 0);
		return NULL;
	}
	setSpec_(specOut_, &sound_->spec);
	setOk_(ok_, 1);
	return result_;
}

static SDL3__Object_ wrapStream_(StreamData_ *s_, int *ok_)
{
	SDL3__Object_ result_;

	result_ = SDL3RawCreateObjectWithDestructor(s_, SDL3__ObjectAudioStream_, 1, destroyStream_);
	if (result_ == NULL) {
		destroyStream_(s_);
		setOk_(ok_, 0);
		return NULL;
	}
	setOk_(ok_, 1);
	return result_;
}

static void voiceSettled_(StreamData_ *s_)
{
	int finished_;

	if (s_ == NULL || s_->kind != STREAM_VOICE_) {
		return;
	}
	SDL_LockAudioStream(s_->stream);
	voiceCheckFinished_(s_);
	finished_ = s_->finished;
	SDL_UnlockAudioStream(s_->stream);
	if (finished_ && ! SDL_AudioStreamDevicePaused(s_->stream)) {
		SDL_PauseAudioStreamDevice(s_->stream);
	}
}

static int positionMs_(StreamData_ *s_)
{
	SDL_AudioSpec in_, out_;
	double inFrame_, inFreq_, ratio_, queuedIn_, fedIn_, playedIn_;
	double durationMs_, ms_;
	Uint64 fed_;
	int queuedBytes_;

	if (s_ == NULL || s_->stream == NULL) {
		return 0;
	}
	if (! SDL_GetAudioStreamFormat(s_->stream, &in_, &out_)) {
		return 0;
	}
	(void) out_;
	inFrame_ = (double) SDL_AUDIO_FRAMESIZE(in_);
	if (inFrame_ <= 0.0 || in_.freq <= 0) {
		return 0;
	}
	inFreq_ = (double) in_.freq;
	ratio_ = (double) SDL_GetAudioStreamFrequencyRatio(s_->stream);
	if (ratio_ <= 0.0) {
		ratio_ = 1.0;
	}
	fed_ = s_->kind == STREAM_VOICE_ ? s_->fed : s_->pushed;
	queuedBytes_ = SDL_GetAudioStreamQueued(s_->stream);
	if (queuedBytes_ < 0) {
		queuedBytes_ = 0;
	}
	fedIn_ = (double) fed_ / inFrame_;
	queuedIn_ = (double) queuedBytes_ / inFrame_;
	playedIn_ = fedIn_ - queuedIn_;
	if (playedIn_ < 0.0) {
		playedIn_ = 0.0;
	}
	ms_ = playedIn_ * 1000.0 / inFreq_;
	durationMs_ = 0.0;
	if (s_->kind == STREAM_VOICE_ && s_->sound != NULL) {
		durationMs_ = (double) soundDurationMs_(s_->sound);
	}
	if (durationMs_ > 0.0) {
		if (s_->loops) {
			ms_ = fmod(ms_, durationMs_);
		} else if (ms_ > durationMs_) {
			ms_ = durationMs_;
		}
	}
	if (ms_ < 0.0) {
		ms_ = 0.0;
	}
	return (int) ms_;
}

void SDL3Audio__Init_(int *ok_)
{
	setOk_(ok_, SDL_InitSubSystem(SDL_INIT_AUDIO));
}

void SDL3Audio__Quit_(void)
{
	SDL_QuitSubSystem(SDL_INIT_AUDIO);
}

void SDL3Audio__GetDeviceFormat_(SDL3Audio__Spec_ *spec_, const OBNC_Td *spec_td_, int *ok_)
{
	SDL_AudioSpec native_;

	(void) spec_td_;
	setSpec_(spec_, NULL);
	if (! SDL_GetAudioDeviceFormat(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &native_, NULL)) {
		setOk_(ok_, 0);
		return;
	}
	setSpec_(spec_, &native_);
	setOk_(ok_, 1);
}

SDL3__Object_ SDL3Audio__LoadWAV_(const char file_[], OBNC_INTEGER file_len, SDL3Audio__Spec_ *spec_, const OBNC_Td *spec_td_, int *ok_)
{
	char *path_;
	SDL_AudioSpec nativeSpec_;
	Uint8 *pcm_ = NULL;
	Uint32 len_ = 0;

	(void) spec_td_;
	setSpec_(spec_, NULL);
	setOk_(ok_, 0);
	path_ = copyString_(file_, file_len);
	if (path_ == NULL) {
		return NULL;
	}
	if (! SDL_LoadWAV(path_, &nativeSpec_, &pcm_, &len_)) {
		SDL_free(path_);
		return NULL;
	}
	SDL_free(path_);
	if (len_ == 0 || ! specValid_(&nativeSpec_)) {
		SDL_free(pcm_);
		return NULL;
	}
	return wrapSound_(&nativeSpec_, pcm_, len_, spec_, ok_);
}

SDL3__Object_ SDL3Audio__LoadWAVFromMemory_(char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, SDL3Audio__Spec_ *spec_, const OBNC_Td *spec_td_, int *ok_)
{
	SDL_IOStream *io_;
	SDL_AudioSpec nativeSpec_;
	Uint8 *pcm_ = NULL;
	Uint32 len_ = 0;

	(void) spec_td_;
	setSpec_(spec_, NULL);
	setOk_(ok_, 0);
	if (data_ == NULL || length_ < 0 || length_ > data_len) {
		return NULL;
	}
	io_ = SDL_IOFromConstMem(data_, (size_t) length_);
	if (io_ == NULL) {
		return NULL;
	}
	if (! SDL_LoadWAV_IO(io_, true, &nativeSpec_, &pcm_, &len_)) {
		return NULL;
	}
	if (len_ == 0 || ! specValid_(&nativeSpec_)) {
		SDL_free(pcm_);
		return NULL;
	}
	return wrapSound_(&nativeSpec_, pcm_, len_, spec_, ok_);
}

void SDL3Audio__CloseSound_(SDL3__Object_ sound_)
{
	if (soundRaw_(sound_) != NULL) {
		SDL3RawSetObject(sound_, NULL, SDL3__ObjectAudioSound_, 0);
	}
}

OBNC_INTEGER SDL3Audio__SoundDurationMs_(SDL3__Object_ sound_)
{
	SoundData_ *native_;

	native_ = soundRaw_(sound_);
	return native_ == NULL ? 0 : (OBNC_INTEGER) soundDurationMs_(native_);
}

void SDL3Audio__SoundFormat_(SDL3__Object_ sound_, SDL3Audio__Spec_ *spec_, const OBNC_Td *spec_td_)
{
	SoundData_ *native_;

	(void) spec_td_;
	native_ = soundRaw_(sound_);
	setSpec_(spec_, native_ == NULL ? NULL : &native_->spec);
}

SDL3__Object_ SDL3Audio__OpenStream_(const struct SDL3Audio__Spec_ *spec_, int *ok_)
{
	SDL_AudioSpec nativeSpec_;
	StreamData_ *s_;
	SDL_AudioStream *stream_;

	setOk_(ok_, 0);
	if (spec_ == NULL) {
		return NULL;
	}
	nativeSpec_.format = (SDL_AudioFormat) spec_->format_;
	nativeSpec_.channels = (int) spec_->channels_;
	nativeSpec_.freq = (int) spec_->freq_;
	if (! specValid_(&nativeSpec_)) {
		return NULL;
	}
	s_ = (StreamData_ *) SDL_calloc(1, sizeof *s_);
	if (s_ == NULL) {
		return NULL;
	}
	s_->kind = STREAM_PUSH_;
	stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &nativeSpec_, NULL, NULL);
	if (stream_ == NULL) {
		SDL_free(s_);
		return NULL;
	}
	s_->stream = stream_;
	if (! SDL_ResumeAudioStreamDevice(stream_)) {
		destroyStream_(s_);
		return NULL;
	}
	return wrapStream_(s_, ok_);
}

void SDL3Audio__CloseStream_(SDL3__Object_ stream_)
{
	if (streamRaw_(stream_) != NULL) {
		SDL3RawSetObject(stream_, NULL, SDL3__ObjectAudioStream_, 0);
	}
}

SDL3__Object_ SDL3Audio__PlaySound_(SDL3__Object_ sound_, int loops_, OBNC_REAL volume_, int *ok_)
{
	SoundData_ *native_;
	StreamData_ *s_;
	SDL_AudioStream *stream_;

	setOk_(ok_, 0);
	native_ = soundRaw_(sound_);
	if (native_ == NULL || native_->length == 0) {
		return NULL;
	}
	if (volume_ < 0.0) {
		return NULL;
	}
	s_ = (StreamData_ *) SDL_calloc(1, sizeof *s_);
	if (s_ == NULL) {
		return NULL;
	}
	s_->kind = STREAM_VOICE_;
	s_->sound = native_;
	s_->loops = loops_ ? 1 : 0;
	SDL_AtomicIncRef(&native_->refs);
	stream_ = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &native_->spec, voiceCallback_, s_);
	if (stream_ == NULL) {
		destroySound_(native_);
		SDL_free(s_);
		return NULL;
	}
	s_->stream = stream_;
	if (volume_ != 1.0) {
		if (! SDL_SetAudioStreamGain(stream_, (float) volume_)) {
			destroyStream_(s_);
			return NULL;
		}
	}
	if (! SDL_ResumeAudioStreamDevice(stream_)) {
		destroyStream_(s_);
		return NULL;
	}
	return wrapStream_(s_, ok_);
}

void SDL3Audio__SetStreamFormat_(SDL3__Object_ stream_, const struct SDL3Audio__Spec_ *spec_, int *ok_)
{
	StreamData_ *s_;
	SDL_AudioSpec nativeSpec_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL || spec_ == NULL || s_->kind == STREAM_VOICE_) {
		setOk_(ok_, 0);
		return;
	}
	nativeSpec_.format = (SDL_AudioFormat) spec_->format_;
	nativeSpec_.channels = (int) spec_->channels_;
	nativeSpec_.freq = (int) spec_->freq_;
	if (! specValid_(&nativeSpec_)) {
		setOk_(ok_, 0);
		return;
	}
	if (! SDL_SetAudioStreamFormat(s_->stream, &nativeSpec_, NULL)) {
		setOk_(ok_, 0);
		return;
	}
	SDL_LockAudioStream(s_->stream);
	if (SDL_GetAudioStreamQueued(s_->stream) <= 0 && SDL_GetAudioStreamAvailable(s_->stream) <= 0) {
		s_->offset = 0;
		s_->fed = 0;
		s_->pushed = 0;
		s_->finished = 0;
		s_->flushed = 0;
	}
	SDL_UnlockAudioStream(s_->stream);
	setOk_(ok_, 1);
}

void SDL3Audio__GetStreamFormat_(SDL3__Object_ stream_, SDL3Audio__Spec_ *spec_, const OBNC_Td *spec_td_, int *ok_)
{
	StreamData_ *s_;
	SDL_AudioSpec native_;

	(void) spec_td_;
	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setSpec_(spec_, NULL);
		setOk_(ok_, 0);
		return;
	}
	if (! SDL_GetAudioStreamFormat(s_->stream, &native_, NULL)) {
		setSpec_(spec_, NULL);
		setOk_(ok_, 0);
		return;
	}
	setSpec_(spec_, &native_);
	setOk_(ok_, 1);
}

void SDL3Audio__PutStreamData_(SDL3__Object_ stream_, char data_[], OBNC_INTEGER data_len, OBNC_INTEGER length_, int *ok_)
{
	StreamData_ *s_;
	int put_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL || s_->kind == STREAM_VOICE_ || data_ == NULL ||
	    length_ < 0 || length_ > data_len) {
		setOk_(ok_, 0);
		return;
	}
	if (length_ == 0) {
		setOk_(ok_, 1);
		return;
	}
	SDL_LockAudioStream(s_->stream);
	put_ = SDL_PutAudioStreamData(s_->stream, data_, (int) length_);
	if (put_) {
		s_->pushed += (Uint64) length_;
	}
	SDL_UnlockAudioStream(s_->stream);
	setOk_(ok_, put_);
}

void SDL3Audio__ClearStream_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;
	int cleared_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	SDL_LockAudioStream(s_->stream);
	cleared_ = SDL_ClearAudioStream(s_->stream);
	if (cleared_) {
		s_->offset = 0;
		s_->fed = 0;
		s_->pushed = 0;
		s_->finished = 0;
		s_->flushed = 0;
	}
	SDL_UnlockAudioStream(s_->stream);
	setOk_(ok_, cleared_);
}

void SDL3Audio__FlushStream_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	setOk_(ok_, s_ != NULL && SDL_FlushAudioStream(s_->stream));
}

void SDL3Audio__PauseStream_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	setOk_(ok_, s_ != NULL && SDL_PauseAudioStreamDevice(s_->stream));
}

void SDL3Audio__ResumeStream_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	if (s_->kind == STREAM_VOICE_) {
		SDL_LockAudioStream(s_->stream);
		if (s_->finished) {
			s_->offset = 0;
			s_->fed = 0;
			s_->flushed = 0;
			s_->finished = 0;
			SDL_ClearAudioStream(s_->stream);
		}
		SDL_UnlockAudioStream(s_->stream);
	}
	setOk_(ok_, SDL_ResumeAudioStreamDevice(s_->stream));
}

void SDL3Audio__StopStream_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	SDL_PauseAudioStreamDevice(s_->stream);
	SDL_LockAudioStream(s_->stream);
	SDL_ClearAudioStream(s_->stream);
	s_->offset = 0;
	s_->fed = 0;
	s_->pushed = 0;
	s_->finished = 0;
	s_->flushed = 0;
	SDL_UnlockAudioStream(s_->stream);
	setOk_(ok_, 1);
}

void SDL3Audio__RestartStream_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return;
	}
	SDL_PauseAudioStreamDevice(s_->stream);
	SDL_LockAudioStream(s_->stream);
	SDL_ClearAudioStream(s_->stream);
	s_->offset = 0;
	s_->fed = 0;
	s_->pushed = 0;
	s_->finished = 0;
	s_->flushed = 0;
	SDL_UnlockAudioStream(s_->stream);
	setOk_(ok_, SDL_ResumeAudioStreamDevice(s_->stream));
}

int SDL3Audio__StreamPaused_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return 0;
	}
	voiceSettled_(s_);
	setOk_(ok_, 1);
	return SDL_AudioStreamDevicePaused(s_->stream) ? 1 : 0;
}

int SDL3Audio__StreamPlaying_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;
	int playing_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return 0;
	}
	if (s_->kind == STREAM_VOICE_) {
		voiceSettled_(s_);
		SDL_LockAudioStream(s_->stream);
		playing_ = ! s_->finished;
		SDL_UnlockAudioStream(s_->stream);
		if (playing_) {
			playing_ = ! SDL_AudioStreamDevicePaused(s_->stream);
		}
	} else {
		int queued_, available_;

		queued_ = SDL_GetAudioStreamQueued(s_->stream);
		available_ = SDL_GetAudioStreamAvailable(s_->stream);
		playing_ = ! SDL_AudioStreamDevicePaused(s_->stream) && (queued_ > 0 || available_ > 0);
	}
	setOk_(ok_, 1);
	return playing_ ? 1 : 0;
}

void SDL3Audio__SetStreamGain_(SDL3__Object_ stream_, OBNC_REAL gain_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	setOk_(ok_, s_ != NULL && SDL_SetAudioStreamGain(s_->stream, (float) gain_));
}

OBNC_REAL SDL3Audio__GetStreamGain_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;
	float gain_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return 0.0;
	}
	gain_ = SDL_GetAudioStreamGain(s_->stream);
	if (gain_ < 0.0f) {
		setOk_(ok_, 0);
		return 0.0;
	}
	setOk_(ok_, 1);
	return (OBNC_REAL) gain_;
}

void SDL3Audio__SetStreamFrequencyRatio_(SDL3__Object_ stream_, OBNC_REAL ratio_, int *ok_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	setOk_(ok_, s_ != NULL && SDL_SetAudioStreamFrequencyRatio(s_->stream, (float) ratio_));
}

OBNC_REAL SDL3Audio__GetStreamFrequencyRatio_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;
	float ratio_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return 0.0;
	}
	ratio_ = SDL_GetAudioStreamFrequencyRatio(s_->stream);
	if (ratio_ <= 0.0f) {
		setOk_(ok_, 0);
		return 0.0;
	}
	setOk_(ok_, 1);
	return (OBNC_REAL) ratio_;
}

OBNC_INTEGER SDL3Audio__GetStreamQueued_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;
	int queued_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return 0;
	}
	queued_ = SDL_GetAudioStreamQueued(s_->stream);
	if (queued_ < 0) {
		setOk_(ok_, 0);
		return 0;
	}
	setOk_(ok_, 1);
	return (OBNC_INTEGER) queued_;
}

OBNC_INTEGER SDL3Audio__GetStreamAvailable_(SDL3__Object_ stream_, int *ok_)
{
	StreamData_ *s_;
	int available_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		setOk_(ok_, 0);
		return 0;
	}
	available_ = SDL_GetAudioStreamAvailable(s_->stream);
	if (available_ < 0) {
		setOk_(ok_, 0);
		return 0;
	}
	setOk_(ok_, 1);
	return (OBNC_INTEGER) available_;
}

OBNC_INTEGER SDL3Audio__StreamPositionMs_(SDL3__Object_ stream_)
{
	StreamData_ *s_;
	OBNC_INTEGER result_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL) {
		return 0;
	}
	SDL_LockAudioStream(s_->stream);
	result_ = (OBNC_INTEGER) positionMs_(s_);
	SDL_UnlockAudioStream(s_->stream);
	return result_;
}

OBNC_INTEGER SDL3Audio__StreamDurationMs_(SDL3__Object_ stream_)
{
	StreamData_ *s_;

	s_ = streamRaw_(stream_);
	if (s_ == NULL || s_->kind != STREAM_VOICE_ || s_->sound == NULL) {
		return 0;
	}
	return (OBNC_INTEGER) soundDurationMs_(s_->sound);
}

void SDL3Audio__Init(void)
{
}
