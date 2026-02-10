#include "Framework.h"
#include "Animator.h"

AnimationClip::AnimationClip(wstring clipName, Texture2D * srcTex, UINT frameCount, D3DXVECTOR2 startPos, D3DXVECTOR2 endPos, bool bReversed)
	: clipName(clipName), frameCount(frameCount), bReversed(bReversed)
{
	srv = srcTex->GetSRV();	//Texture2D꺼를 받는구나..

	float imageWidth = (float)srcTex->GetWidth();	//록맨 이미지 원본의 가로.
	float imageHeight = (float)srcTex->GetHeight();	//록맨 이미지 원본의 세로.

	//이미지의 클립사이즈를 구해야 해.(이미지의 실제 크기?)
	D3DXVECTOR2 clipSize = endPos - startPos;	//이거 록맨 사이즈 위에 한 줄임.
	D3DXVECTOR2 frameSize;	//록맨 갯수 말하는겨. 프레임이 반복 될 때마다 출력되는 그림 한 칸 말하는거야!!!!
	frameSize.x = clipSize.x / frameCount;
	frameSize.y = clipSize.y;

	D3DXVECTOR2 texelSize = D3DXVECTOR2(1.0f / imageWidth, 1.0f / imageHeight);
	texelFrameSize = D3DXVECTOR2(frameSize.x * texelSize.x, frameSize.y * texelSize.y);	//UV상의 프레임사이즈 크기.
	D3DXVECTOR2 texelStartPos = D3DXVECTOR2(startPos.x * texelSize.x, startPos.y * texelSize.y);	//UV좌표계로 옮기는 중이야.
	for (UINT i = 0; i < frameCount; i++)
	{
		D3DXVECTOR2 keyframe;
		keyframe.x = texelStartPos.x + i * texelFrameSize.x;
		keyframe.y = texelStartPos.y;
		keyframes.push_back(keyframe);
	}
	//이제 Map 으로 좌표 대응 시켜서 사진을 넣을거야. 왼쪽 위랑 오른쪽 밑을 대응시키면 되나보다.

}

Animator::Animator()
{
}

Animator::~Animator()
{
	for (auto clip : animClips)
		SAFE_DELETE(clip.second);
}

void Animator::Update()
{
	if (deltaTime > playRate)
	{
		if (currentClip->bReversed == false)
		{
			currentFrame = currentClip->keyframes[currentFrameIndex];
			currentFrameIndex++;	//무한정 커지면 인덱스가 넘어 갈꺼야. 그거 다시 처음으로 되돌리면 반복 시키면 된다.
			
			if (currentFrameIndex == currentClip->frameCount)
			currentFrameIndex = 0;
		}
		else	//역방향일 경우
		{
			currentFrame = currentClip->keyframes[currentFrameIndex];
			currentFrameIndex--;

			if (currentFrameIndex == -1)
				currentFrameIndex = currentClip->frameCount - 1;
		}
		deltaTime = 0.0f;
	}
	else
	{
		deltaTime += Time::Delta();
	}
}

void Animator::AddAnimClip(AnimationClip * animClip)
{
	//friend쓰자. 
	animClips.insert(make_pair(animClip->clipName, animClip));
}

void Animator::SetCurrentAnimClip(wstring clipName)	
{
	if (currentClip == nullptr)
		currentClip = animClips[clipName];		//맨 처음에 실행될 땐 널포니까, animClips맵에 넣은 RunR을 넣는거야.
	else if (clipName == currentClip->clipName)	//현재 재생되고 있는게 다시 재생 안되도록 만들어준다. fmod 안되게..
		return;

	//맨처음 or 방향을 바꿨을 때 여기로 들어오는거 같은데?
	if (animClips.find(clipName) != animClips.end())	//find해서 인수 못 찾으면, end가 반환된다. 이건 찾는다면 말하는거야.
	{
		currentClip = animClips.find(clipName)->second;	//key - value. 우리가 필요한건 value라 second넣음. key는 first
		deltaTime = 0.0f;

		if (currentClip->bReversed == true)	//역방향으로 바꿨을때 시작 모션.
			currentFrameIndex = currentClip->frameCount - 1;
		else	//순방향일 때 시작 모션.
			currentFrameIndex = 0;

		currentFrame = currentClip->keyframes[currentFrameIndex];
		if (func != nullptr)
			func(currentClip->srv);
	}
}

bool Animator::CheckAnimClipDuplication(wstring clipName)
{
	return animClips.find(clipName) != animClips.end();	//있으면 true
}
