#pragma once

class Camera : public SingletonBase<Camera>
{
	friend class SingletonBase<Camera>;
public:
	void Move();

	void SetPosition(Vector3 position);

	void Update();
	void Render();	//카메라는 그릴게 없는데 왜 있지? view하고 projection넣을라고.

	void UpdateView();
	
	Matrix& GetView() { return view; }
	Matrix& GetProjection() { return proj; }

	void UnProjection(Vector3* out, Vector3 source, Matrix world);	//마우스를 언프로젝션해서 source에 넘겨줄거야.
	void SetPositionToOrigin();

	void SetTileMapBoundary(RectEdge* edges) { this->mapBoundary = *edges; }
private:
	Camera();
	~Camera();

private:
	VPBuffer* VPB = nullptr;
	D3DXMATRIX view, proj;

	D3DXVECTOR3 position = D3DXVECTOR3(0, 0, 0);	//카메라 위치 방향
	D3DXVECTOR3 forward = D3DXVECTOR3(0, 0, 1);	//전방방향(카메라가 바라보는 방향이 아니라)
	D3DXVECTOR3 up = D3DXVECTOR3(0, 1, 0);	//카메라 상단 벡터 방향.

	float cameraSpeed = 100.0f;

	float tempX = 0, tempY = 0;

	RectEdge mapBoundary;
};