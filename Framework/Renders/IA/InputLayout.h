#pragma once

class InputLayout
{
public:
	~InputLayout();

	void Create(D3D11_INPUT_ELEMENT_DESC* desc, const UINT& count, ID3DBlob* blob);	//1인자 : 배열(포인터라)
	void SetIA();

private:
	ID3D11InputLayout* inputLayout = nullptr;

};