#pragma once

class IObject
{
public:
	//여기서 함수 바꾸면, 상속 받은거에서 다 바꿔줘야 하잖아? 그거 싫어서 함수 몇 개 추가 해주었다.
	virtual void Init() = 0;	//생성자 대체. 객체를 호출할꺼야.
	virtual void Destroy() = 0;	//소멸자 대체.

	virtual void Update() = 0;	//매 프레임마다 연산되는 것들 여기다가 넣을꺼야.

	virtual void PreRender() = 0;	//렌더가 들어가기 전에 하는 작업들을 여기다가 넣을게. ex)render to texture(RTT).
	virtual void Render() = 0;
	virtual void PostRender() = 0;	//Post : ~ 후에. post effect라고 해서 후처리라고 불러. ex)FPS게임 줌 땡길 때, 줌 외에는 검은색이잖아. 그것 처럼, 이미 그려진거에서 또 추가해서 effect를 넣는거야.

	virtual void GUI() = 0;	//UI에 관련된건 여기다가 넣는다.
};
/*
	void Init() override{};
	void Destroy() override{};

	void Update() override{};

	void PreRender() override{};
	void Render() override{};
	void PostRender() override{};

	void GUI() override{};
*/
