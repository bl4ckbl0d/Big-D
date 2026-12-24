#include"audio.h"



MIX_Mixer* audio_controlador::mixer = NULL;
std::vector<MIX_Audio*> audio_controlador::audios = {};


void audio_controlador::init() {
	if (!MIX_Init())
	{
		SDL_Log("Erro ao inicializar Mixer: %s", SDL_GetError());
	}
	else {
		mixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, NULL);
		if (mixer != NULL)
		{
			for (int i = 0; i < AUDIO_END; i++) {

				MIX_Audio* load = MIX_LoadAudio(mixer, arquivos_musica[i], true);
				if (load == NULL) {
					SDL_Log("Falha em carregar arquivo(%s) ERRO: %s", arquivos_musica[i], SDL_GetError());
				}
				audios.push_back(load);//adiciona memo assim pra n quebrar a ordem painho
			}
		}
		else {
			SDL_Log("Falha em inicializar mixer de audio: %s", SDL_GetError());
		}

	}

}

MIX_Audio* audio_controlador::get_audio(audio_id id) {
	MIX_Audio* to_ret = NULL;
	if (id >= 0 && id < audios.size()) {
		to_ret = audios.at(id);
	}
	return to_ret;
}


/*---------------------------------------------------------*/
//repeat -1== loop infinito
audio::audio(audio_id id,int repeat,float vol) {
	data = audio_controlador::get_audio(id);
	volume = vol;
	loop = repeat;
	track = NULL;
	if (data != NULL) {
		track = MIX_CreateTrack(audio_controlador::get_mixer());
		MIX_SetTrackAudio(track, data);
		MIX_SetTrackGain(track, volume);
	}
	else {
		SDL_Log("Falha em criar Audio(%i), dados inexistentes ",id);
	}
}

void audio::tocar() {
	if (track != NULL) {
		MIX_SetTrackLoops(track, loop);
		MIX_PlayTrack(track, 0);
	}
}

void audio::set_loop(int op) {
	loop = op;
}

audio::~audio() {
	MIX_DestroyTrack(track);
}