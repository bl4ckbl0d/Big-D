/*
* Um controlador de Audio!
* 
* 
* 
* 
*/


#include"SDL3/SDL_audio.h"
#include"SDL3/SDL.h"
#include"SDL3_mixer/SDL_mixer.h"
#include"vector"
#ifndef MY_AUDIO_H
#define MY_AUDIO_H

/*
* 
* A classe carrega todos os audios no controlador, num grande vetor de ponteiros
* Cada classe de audio é incializada um ponteiro para um desses audios e os controlando,
* idependentemente, dessa forma cada objeto trabalha apenas com um audio, e nao um audio controller
* para que mudanças futuras sejam mais palpaveis e nao tenhamos que mudar cada chamada de audio
* dentro de cada classe.
* Como um mesmo Mix_audio pode alimentar varias tracks diferentes, por ex mesmo som de abertura de porta
* sobreposto, não é necessario carregar um arquivo + d uma vez ou manter ownership do audio
*/

/*Tracks sao alocadas sob demanda, audios sao carregados na inicialziação do jogo
* 
* 
*/


typedef void(*fptr_audioend_callback)(void* params);

enum audio_id
{AUDIO_TESTE,
AUDIO_END};

static const char* arquivos_musica[] = {
	"teste.mp3",
};




class audio_controlador {
private:
	static MIX_Mixer* mixer;
	static std::vector<MIX_Audio*> audios;
public:
	static void init();
	static MIX_Audio* get_audio(audio_id id);
	static MIX_Mixer* get_mixer() {return mixer;}

};

class audio {
private:
	MIX_Audio* data;//deleta isso nao fazendo favor
	MIX_Track* track;//deleta isso sim !
	float volume;
	int loop;
public:
	void set_volume(float vol) { volume = vol; }//muda volume da 
	void tocar();//coloca track para tocar
	void set_loop(int op);//muda o numero de loops da track
	audio(audio_id id,int repeat=0,float vol=1.0f);
	~audio();
};



#endif