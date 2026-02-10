#pragma once

//전역으로 정의 할 거 아니라서 여기다가 해줄게

#include <FMod/fmod.h>

class SoundSystem
{
public:
	SoundSystem();
	~SoundSystem();

	void CreateBGSound(const string& fileName, string soundName);	//배경음악, 효과음악 따로 만들거야.
	void CreateEffectSound(const string& fileName, string soundName);	//효과음악은 무한재생되면 안되니까 따로 만들어줌.

	void Play();	//음악 재생을 시켜볼게. 재생 버튼을 누른거야 이건.
	void Stop();	//음악을 스탑시켜볼게.
	void Pause();

	void Update();	//이건 노래 상태를 갱신하는거지.

	void GUI();
private:
	FMOD_SYSTEM* system = nullptr;	//DirectX에 DEVICE같은거야. Create할 때 많이 쓴거.
	FMOD_SOUND* sound = nullptr;	//sound 객체? 음악 파일 불러와서 메모리에 옮길 때 쓰는거
	FMOD_CHANNEL* channel = nullptr;	//동시에 여러가지 사운드가 재생되는걸 여러가지 채널에서 나온다고 말한다. 그 채널을 관리하는거야. 

	float volume = 1.0f;
	string soundName = "";
	bool bMute = false;	//음소거 여부
	bool bLoop = false;
};