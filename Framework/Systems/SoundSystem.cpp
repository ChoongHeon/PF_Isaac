#include "Framework.h"
#include "SoundSystem.h"

SoundSystem::SoundSystem()
{
	FMOD_RESULT result = FMOD_System_Create(&system);	//HRESULT hr 같은거야.
	if (result != FMOD_OK)
		assert(false);					//S_OK대신에 이거 들어감.
	
	FMOD_System_Init(system, 32, FMOD_INIT_NORMAL, nullptr);	//시스템 초기화를 하는거야. 2인자 : 최대 채널. 3인자 : 옵션. 4인자 : 외장 사운드카드
}

SoundSystem::~SoundSystem()
{
	FMOD_Sound_Release(sound);	//마치 SAFE_RELEASE인데 여긴 이렇게 함.
	FMOD_System_Close(system);	//시스템을 해재하기 위해서는, 재생되고 있는 사운드를 다 종료하고 해제해야 한다. 그 닫는과정.
	FMOD_System_Release(system);	
}

void SoundSystem::CreateBGSound(const string & fileName, string soundName)
{
	FMOD_RESULT result = FMOD_System_CreateSound(system, fileName.c_str(), FMOD_LOOP_NORMAL, nullptr, &sound);	//3인자 : 모드인데, 배경음악 끝나도 계속 재생되는거. 4인자 : 옵션.
	if (result != FMOD_OK)
		assert(false);

	this->soundName = soundName;
	bLoop = true;
}

void SoundSystem::CreateEffectSound(const string & fileName, string soundName)
{
	FMOD_RESULT result = FMOD_System_CreateSound(system, fileName.c_str(), FMOD_DEFAULT, nullptr, &sound);	//3인자 : 모드인데, 배경음악 끝나도 계속 재생되는거. 4인자 : 옵션.
	if (result != FMOD_OK)
		assert(false);

	this->soundName = soundName;
}

void SoundSystem::Play()
{
	FMOD_System_PlaySound(system, FMOD_CHANNEL_FREE, sound, false, &channel);	//2인자 : 어디 채널에서 재생할래? 남는데 아무데나요.
}

void SoundSystem::Stop()
{
	FMOD_Channel_Stop(channel);
}

void SoundSystem::Pause()
{
	FMOD_System_PlaySound(system, FMOD_CHANNEL_FREE, sound, true, &channel);
}

void SoundSystem::Update()
{
	FMOD_System_Update(system);
	
	FMOD_Channel_SetVolume(channel, volume);
	FMOD_MODE mode = bLoop ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF;	//Loop에 관한거야.
	FMOD_Channel_SetMode(channel, mode);

	FMOD_Channel_SetMute(channel, bMute);
}

void SoundSystem::GUI()
{
	if (ImGui::BeginMenu(soundName.c_str()))
	{
		ImGui::SliderFloat("Volume", &volume, 0, 1.0f, "%.1f");
		ImGui::Checkbox("Mute", &bMute);
		ImGui::Checkbox("Loop", &bLoop);
		ImGui::EndMenu();
	}
}
