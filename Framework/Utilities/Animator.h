#pragma once

//애니매이션 클립, 애니메이터 둘 다 만들게.

class AnimationClip
{
	friend class Animator;	//friend 클래스는 public이든 private든 상관x
public:
	AnimationClip
	(
		wstring clipName,
		Texture2D* srcTex,	//쉐이더 받을거임.
		UINT frameCount,
		D3DXVECTOR2 startPos,
		D3DXVECTOR2 endPos,
		bool bResversed = false
	);

	wstring GetClipName() { return clipName; }

private:
	wstring clipName = L"";
	vector<D3DXVECTOR2> keyframes;	//이미지의 시작uv(왼쪽 위 시작 위치)
	D3DXVECTOR2 texelFrameSize = D3DXVECTOR2(0, 0);	//uv좌표상에서 이미지 크기.(오른쪽 밑 좌표 찾기 위한거)
	UINT frameCount = 0;
	ID3D11ShaderResourceView* srv = nullptr;	//그릴꺼라 필요해. srv를 textures에서 지워준대..
	bool bReversed = false;
};

class Animator	//Animation Clip을 재생시킬꺼야.
{
public:
	Animator();
	~Animator();

	void Update();	//애니매이션 돌릴꺼
	void AddAnimClip(AnimationClip* animClip);	//애니매이션클립 추가하면 여기로 넣을꺼.

	D3DXVECTOR2 GetCurrentFrame() { return currentFrame; }
	D3DXVECTOR2 GetTexelFrameSize() { return currentClip->texelFrameSize; }	//AnimationClip에서 가져오는거잖아. 그러면 궁금증이 생겨. texelFrameSize가 생성자로 부터 정의 되는건지, 아니면 다른 멤버함수에 의해서 정의되는건지. 다행히 이건 생성자에 의해서 정의되는거라 불러오면 값이 들어가 있을꺼야.
	void SetCurrentAnimClip(wstring clipName);

	void SetSRVFunc(function <void(ID3D11ShaderResourceView*)> func)
	{
		this->func = func;
	}

	void SetMoveLeftClip(AnimationClip* clip)
	{
		moveLeft = clip;
		AddAnimClip(clip);
	}
	void SetMoveRightClip(AnimationClip* clip)
	{
		moveRight = clip;
		AddAnimClip(clip);
	}
	void SetMoveUpClip(AnimationClip* clip)
	{
		moveUp = clip;
		AddAnimClip(clip);
	}
	void SetMoveDownClip(AnimationClip* clip)
	{
		moveDown = clip;
		AddAnimClip(clip);
	}
	void SetIdleClip(AnimationClip* clip)
	{
		idle = clip;
		AddAnimClip(clip);
	}

	void SetAttackedRunDClip(AnimationClip* clip)
	{
		AttackedRunD = clip;
		AddAnimClip(clip);
	}

	void SetAttackedRunUClip(AnimationClip* clip)
	{
		AttackedRunU = clip;
		AddAnimClip(clip);
	}

	void SetAttackedRunLClip(AnimationClip* clip)
	{
		AttackedRunL = clip;
		AddAnimClip(clip);
	}

	void SetAttackedRunRClip(AnimationClip* clip)
	{
		AttackedRunR = clip;
		AddAnimClip(clip);
	}

	void SetIssacTearsClip(AnimationClip* clip)
	{
		IsaacTears = clip;
		AddAnimClip(clip);
	}

	void SetBombClip(AnimationClip* clip)
	{
		bomb = clip;
		AddAnimClip(clip);
	}

	void PlayMoveLeft(bool isAttacked)
	{
		if (isAttacked)
			SetCurrentAnimClip(AttackedRunL->clipName);
		else
			SetCurrentAnimClip(moveLeft->clipName);
	}
	void PlayMoveRight(bool isAttacked)
	{
		if (isAttacked)
			SetCurrentAnimClip(AttackedRunR->clipName);
		else
			SetCurrentAnimClip(moveRight->clipName);
	}
	void PlayMoveUp(bool isAttacked)
	{
		if (isAttacked)
			SetCurrentAnimClip(AttackedRunU->clipName);
		else
			SetCurrentAnimClip(moveUp->clipName);
	}
	void PlayMoveDown(bool isAttacked)
	{
		if (isAttacked)
			SetCurrentAnimClip(AttackedRunD->clipName);
		else
			SetCurrentAnimClip(moveDown->clipName);
	}
	void PlayMoveIdle(bool isAttacked)
	{
		if (isAttacked)
			SetCurrentAnimClip(AttackedRunD->clipName);
		else
			SetCurrentAnimClip(idle->clipName);
	}

	void PlayBomb()
	{
		SetCurrentAnimClip(bomb->clipName);
	}

	void PlayIsaacTears() { SetCurrentAnimClip(IsaacTears->clipName); }

	bool CheckAnimClipDuplication(wstring  clipName);

private:
	unordered_map<wstring, AnimationClip*> animClips;
	AnimationClip* currentClip = nullptr;	//현재 재생될 클립
	UINT currentFrameIndex = 0;	//현재 재생되고 있는 프레임이 몇 번째인지.
	D3DXVECTOR2 currentFrame = D3DXVECTOR2(0, 0);	//현재 재생되고 있는 애니매이션의 프레임.(위치 말하는듯)

	AnimationClip* idle = nullptr;
	AnimationClip* moveLeft = nullptr;
	AnimationClip* moveRight = nullptr;
	AnimationClip* moveUp = nullptr;
	AnimationClip* moveDown = nullptr;
	AnimationClip* AttackedRunD = nullptr;
	AnimationClip* AttackedRunU = nullptr;
	AnimationClip* AttackedRunL = nullptr;
	AnimationClip* AttackedRunR = nullptr;
	AnimationClip* bomb = nullptr;

	AnimationClip* IsaacTears = nullptr;

	float deltaTime = 0.0f;	//프레임 속도 너무 빠르지 않게 조정하는거.
	float playRate = 1.0f / 15.0f;	//나중에 UI로 조정할거야.

	function<void(ID3D11ShaderResourceView*)> func = nullptr;

};