#pragma once

class Rect
{
public:
	Rect(D3DXVECTOR3 position, D3DXVECTOR3 size, float rotation);
	virtual ~Rect();

	void Update();
	void Render();
	virtual void GUI();

	void Move();

	void CheckIntersect(Rect* other);	//충돌할 놈이 있어야 되니 매개변수 추가함.
protected:
	void TransformedVertices();
	void UpdateWorld();
	void UpdateColor(D3DXCOLOR color);

	vector<VertexColor> vertices;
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

	//ID3D11SamplerState* sampler = nullptr;

	RectEdge r;
	bool bIntersect = false;	//충돌했는지 안 했는지 알려주는거야.

	float speed = 100.0f;

	TransformData transform;
	class OBB* obb = nullptr;
};