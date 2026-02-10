#pragma once

class TextureRect
{
public:
	TextureRect(D3DXVECTOR3 position, D3DXVECTOR3 size, float rotation);
	~TextureRect();

	void Update();
	void Render();
	void GUI();

	Vector3 GetPosition() { return position; }
	void SetPosition(Vector3 position) { this->position = position; }

	void Move();

	void SetShader(wstring shaderPath);

	void CheckIntersect(TextureRect* other);	//충돌할 놈이 있어야 되니 매개변수 추가함.
	void SetSRV(wstring path);
	void SetSRV(ID3D11ShaderResourceView* srv) { this->srv = srv; }

	Vector3 GetCenterPosition() { return Vector3(position.x + size.x / 2.0f, position.y + size.y / 2.0f, 0.0f); }
	Vector3 GetCenterPositionSS();	//SS: ScreenSpace

	TransformData* GetTransformData() { return &tfData; }

	RectEdge GetRectEdge() { return r; }

	bool GetCheck() { return check; }
	void SetCheck(bool check) { this->check = check; }

protected:
	void TransformedVertices();
	void UpdateWorld();

	vector<VertexTexture> vertices;
	VertexBuffer* VB = nullptr;

	vector<UINT> indices;
	IndexBuffer* IB = nullptr;

	VertexShader* VS = nullptr;		
	PixelShader* PS = nullptr;		

	InputLayout* IL = nullptr;

	WorldBuffer* WB = nullptr;
	D3DXMATRIX world, S, R, T;

	D3DXVECTOR3 position;
	D3DXVECTOR3 size;
	float rotation;

	ID3D11ShaderResourceView* srv = nullptr;

	ID3D11BlendState* blendEnabled = nullptr;
	ID3D11BlendState* blendDisabled = nullptr;

	RectEdge r;
	bool bIntersect = false;	//충돌했는지 안 했는지 알려주는거야.

	float speed = 500.0f;

	function<void(ID3D11ShaderResourceView*)> func = nullptr;

	TransformData tfData;

	bool check = false;	//iter로 삭제하면 이상하게 삭제되어서 이것이 true면 삭제되게 해줌.
};

