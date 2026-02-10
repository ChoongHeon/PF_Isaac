#include "Framework.h"
#include "AnimationRect.h"
#include "Utilities/Animator.h"

AnimationRect::AnimationRect(D3DXVECTOR3 position, D3DXVECTOR3 size)
	: TextureRect(position, size, 0)
{

	SetShader(ShaderPath + L"VertexAnimation.hlsl");
	
	{
		D3D11_SAMPLER_DESC desc;
		States::GetSamplerDesc(&desc);
		States::CreateSampler(&desc, &samplerLinear);

		desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
		States::CreateSampler(&desc, &samplerPoint);
	}

	{
		D3D11_BLEND_DESC desc;
		States::GetBlendDesc(&desc);
		States::CreateBlend(&desc, &blendDisabled);
		//알파블랜드를 켜준다?
		//dest가 밑에 깔린 색깔, src가 위에 깔린 색깔. 이걸 섞을건데 어떻게 섞을건지에 관련된게 blendState고,,
		//sourceblend가 섞을건데 어떤 비율로 섞을꺼야? 물어보는겨. SRC_ALPHA 알파가 1이면 위에 깔린거고 밑에 깔린거면 0이야.
		//록맨의 색깔은 알파가 1이고, 배경화면은 알파가 0 이다.
		//Dest는 Inv이라, 1 - X 뭐 이런식으로 들어감.
		//D3D11_BLEND_OP_ADD이 섞을 때 더한다는 거야.
		desc.RenderTarget[0].BlendEnable = true;
		desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
		desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
		desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
		States::CreateBlend(&desc, &blendEnabled);

	}

}

AnimationRect::~AnimationRect()
{
	SAFE_RELEASE(blendEnabled);
	SAFE_RELEASE(blendDisabled);
	
	SAFE_RELEASE(samplerPoint);
	SAFE_RELEASE(samplerLinear);
}

void AnimationRect::Update()
{
	animator->Update();

	{
		D3D11_MAPPED_SUBRESOURCE subResource;
		DC->Map(VB->GetResource(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subResource);
		
		vertices[0].uv = D3DXVECTOR2(animator->GetCurrentFrame().x, animator->GetCurrentFrame().y + animator->GetTexelFrameSize().y);
		vertices[1].uv = animator->GetCurrentFrame();
		vertices[2].uv = animator->GetCurrentFrame() + animator->GetTexelFrameSize();
		vertices[3].uv = D3DXVECTOR2(animator->GetCurrentFrame().x + animator->GetTexelFrameSize().x, animator->GetCurrentFrame().y);
		memcpy(subResource.pData, vertices.data(), sizeof(VertexTexture) * vertices.size());
		DC->Unmap(VB->GetResource(), 0);

	}

	UpdateWorld();
}

void AnimationRect::Render()
{
	DC->OMSetBlendState(blendEnabled, nullptr, 0xffffffff);	//뭔 차인지 모르겠는데?
	DC->PSSetSamplers(0, 1, &samplerPoint);	//뭔가 이거 하니까 록맨이 더 선명해진다. POINT랑 LINEAR의 차이는 잘 모르겠다. 순서도 관련이 있네.
	//자식클래스에서 부모 클래스 호출하는 방법.
	//1. TextureRect::Render(); 해도 되고, 밑에꺼 해도 됨.
	__super::Render();	//__super가 부모클래스에 접근하는거야.
	DC->PSSetSamplers(0, 1, &samplerLinear);	//뭔가 이거 하니까 록맨이 더 선명해진다. POINT랑 LINEAR의 차이는 잘 모르겠다. 순서도 관련이 있네.
	DC->OMSetBlendState(blendDisabled, nullptr, 0xffffffff);	//뭔 차인지 모르겠는데?
}

void AnimationRect::Move()
{
	if (Keyboard::Get()->Press(VK_LSHIFT)) return;

	__super::Move();
}

void AnimationRect::Move(Vector3 destination)
{
	this->position = destination;
	
	UpdateWorld();
}

void AnimationRect::SetAnimator(Animator * animator)
{
	this->animator = animator;
	function<void(ID3D11ShaderResourceView*)> func
		= bind(&AnimationRect::SetSRV, this, placeholders::_1);
	animator->SetSRVFunc(func);
}
