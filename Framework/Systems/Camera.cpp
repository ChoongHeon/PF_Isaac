#include "Framework.h"
#include "Camera.h"

void Camera::Move()
{
	if (KeyPress(VK_LSHIFT))
	{
		if (KeyPressUp)
			position.y += cameraSpeed * Time::Delta();
		else if (KeyPressDown)
			position.y -= cameraSpeed * Time::Delta();

		if (KeyPressLeft)
			position.x -= cameraSpeed * Time::Delta();
		else if (KeyPressRight)
			position.x += cameraSpeed * Time::Delta();
	}

}

void Camera::SetPosition(Vector3 position)
{
	if ((position.x - WinMaxWidth / 2 < mapBoundary.LT.x
		|| position.x + WinMaxWidth / 2 > mapBoundary.RB.x) == false)
	{
		tempX = position.x - WinMaxWidth / 2;
	}
	if ((position.y - WinMaxHeight / 2 < mapBoundary.RB.y
		|| position.y + WinMaxHeight / 2 > mapBoundary.LT.y) == false)
	{
		tempY = position.y - WinMaxHeight / 2;
	}

	this->position = Vector3(tempX, tempY, 0);
	UpdateView();
}

void Camera::Update()
{
	//Move();
	UpdateView();
}

void Camera::Render()
{
	VPB->SetVSBuffer(1);
}

void Camera::UpdateView()
{
	D3DXMatrixLookAtLH(&view, &position, &(position +forward), &up);
	//이제 이걸 버퍼에 넣어야 쉐이더에 들어간다.
	VPB->SetView(view);
}

void Camera::UnProjection(Vector3 * out, Vector3 source, Matrix world)	//1인자가 언프로젝션 한 결과야.
{
	//Local - world - view - projection - viewport
	//viewport연산된걸 projection으로 빼는게 
	/*NDC -> viewport
	x = (NDC.x + 1) * viewport.width * 0.5f + Viewport.TopLeftX;	
	y = (1 - NDC.y) * viewport.height * 0.5f + Viewport.TopLeftY;
	*/
	//NDC.x, NDC.y를 역계산해서 구하는거야.

	Vector3 position = source;

	out->x = (position.x * 2.0f / WinMaxWidth) - 1.0f;
	out->y = (position.y * 2.0f / WinMaxHeight) - 1.0f;	//원래대로라면 1에서 빼줘야 하는데 마우스 좌표 우리가 이미 뒤집었기 때문에 할 필요 없다.
	out->z = position.z;

	//이제 projection 부터 world로 역행렬 곱할거야. 결합법칙 성립해
	Matrix wvp = world * view * proj;
	D3DXMatrixInverse(&wvp, nullptr, &wvp);	//3인자 역행렬 취한게 1인자로 들어간다. 2인자는 수학에서의 determinent뭐였지?
	D3DXVec3TransformCoord(out, out, &wvp);	//2인자를 3인자 곱해서 1인자로 넣는거인듯.	2인자를 3인자 공간으로 이동시킨 결과물이 1인자라고 표현하네.
	//이렇게 하면 local 공간으로 옮긴거야.

}

void Camera::SetPositionToOrigin()
{
	D3DXMatrixLookAtLH(&view, &Vector3(0, 0, 0), &forward, &up);
	VPB->SetView(view);
	VPB->SetVSBuffer(1);
}

Camera::Camera()	
{
	VPB = new VPBuffer();

	D3DXMatrixIdentity(&view);
	//D3DXMatrixOrthoLH(&proj, WinMaxWidth, WinMaxHeight, 0, 1);
	D3DXMatrixOrthoOffCenterLH(&proj, 0, WinMaxWidth, 0, WinMaxHeight, 0, 1);
	VPB->SetView(view);
	VPB->SetProj(proj);
}

Camera::~Camera()
{
	SAFE_DELETE(VPB);
}
