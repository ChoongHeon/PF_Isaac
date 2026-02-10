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


float4 PS(PixelInput input) : SV_Target
{
    
    float4 color = 0;
        color = sourceTex.Sample(samp, input.uv);
    
    clip(color.a - 0.9f);
    
        return color;
}