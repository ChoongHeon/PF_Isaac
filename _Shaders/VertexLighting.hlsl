//파일 추가 > HLSL에서 만들어주었다.
//.hlsl = high level shader language 라는 뜻이야. shading program 하는 언어라는 뜻이야 걍. 기본문법은 C랑 비슷해.
//도구 > 확장 및 업데이트 > 온라인 > hlsl 검색 > 다운로드

struct VertexInput
{
	float4 position : POSITION0;
	float2 uv : TEXCOORD0;
	
};

struct PixelInput
{
	float4 position : SV_POSITION0;
    float2 uv : TEXCOORD0;
};

cbuffer TransformData : register(b0)
{
    matrix _world;
}

cbuffer VPBuffer : register(b1)
{
    matrix _view;
    matrix _proj;
} 

PixelInput VS(VertexInput input)
{
	PixelInput output;

    output.position = mul(input.position, _world);
    output.position = mul(output.position, _view);
    output.position = mul(output.position, _proj);
  
	output.uv = input.uv;

	return output;
}

Texture2D sourceTex : register(t0);
SamplerState samp : register(s0);

cbuffer LightBuffer : register(b0)
{
    float3 _mPos;
}

float GetLightAmount(float2 uv, float2 pos)
{
    float dx = (uv.x - pos.x) * 1280 / 720;
    float dy = (uv.y - (1 - pos.y));
    float dist = sqrt(pow(dx, 2) + pow(dy, 2));
    
    if(dist < 0.2f)
        return (0.2f - dist) / 0.2f;
    else
        return 0.0f;
}

float4 PS(PixelInput input) : SV_Target
{
    float4 color = 0;
    color = sourceTex.Sample(samp, input.uv);
    float amount = GetLightAmount(input.uv, _mPos.xy);
    amount += GetLightAmount(input.uv, float2(0.3f, 0.4f));
    //amount = clamp(amount, 0.0f, 1.0f);
    amount = saturate(amount);
   //color.rgb *= max(amount, amount2);
    color.rgb *= amount;
   
    return color;
}