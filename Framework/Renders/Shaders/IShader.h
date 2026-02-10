#pragma once

class IShader
{
public:
	virtual void Create(const wstring path, const string entryName) = 0;	//2인자 : 진입점
	virtual void Clear() = 0;	//객체를 날려주기 위해서
	virtual void SetShader() = 0;

protected:
	void CompileShader(wstring path, string entryname, string profile, ID3DBlob** blob); //3인자 : version(VS_5이런거)
	
	wstring path = L"";
	string entryName = "";

private:
	void CheckShaderError(HRESULT hr, ID3DBlob* error);	//에러 메세지가 안 뜨고 다른 곳으로 가는데, 그걸 Blob에 넣고, 메세지박스에 넣어서 어디에 오류가 있는지 확인할거야.
	

};