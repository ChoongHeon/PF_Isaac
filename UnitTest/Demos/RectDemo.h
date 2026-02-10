#pragma once

class RectDemo : public IObject
{
public:
	void Init() override;
	void Destroy() override;

	void Update() override;

	void PreRender() override{};
	void Render() override;
	void PostRender() override{};

	void GUI() override;

private:
	
	class Rect* r1 = nullptr;
	class Rect* r2 = nullptr;

	//vector<class Rect*> rects;
};