#pragma once
class Program : public IObject
{
public:
	void Init() override;	
	void Destroy() override;	

	void Update() override;	

	void PreRender() override;
	void Render() override;
	void PostRender() override;

	void GUI() override;	

private:
	void PrintFPS();
	void PrintMousePos();
	void MainMenu();
	void Push(IObject* obj);
	
	vector<IObject*> objs;	//¸ÓÁö?

	bool bFps = true;
	bool bMouse = true;
};

