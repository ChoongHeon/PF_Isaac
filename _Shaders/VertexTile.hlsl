//파일 추가 > HLSL에서 만들어주었다.
//.hlsl = high level shader language 라는 뜻이야. shading program 하는 언어라는 뜻이야 걍. 기본문법은 C랑 비슷해.
//도구 > 확장 및 업데이트 > 온라인 > hlsl 검색 > 다운로드

struct VertexInput
{
	float4 position : POSITION0;
	float2 uv : TEXCOORD0;
    float2 uv2 : TEXCOORD1;
    float4 color : COLOR0;
    uint index : INDEX0;
};

struct PixelInput
{
	float4 position : SV_POSITION0;
    float2 uv : TEXCOORD0;
    float2 uv2 : TEXCOORD1;
    float4 color : COLOR0;
    uint index : INDEX0;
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
    output.uv2 = input.uv2;
    output.color = input.color;
    output.index = input.index;
    
	return output;
}

Texture2D sourceTex : register(t0);
SamplerState samp : register(s0);

cbuffer TileBuffer : register(b0)
{
    uint _tileIndex;
}

float4 PS(PixelInput input) : SV_Target	// 여기가 파이프라인에서 PS부분.
{
    float4 result = 0;
    
    float4 color = sourceTex.Sample(samp, input.uv);
    
    if (input.uv.x > 0.0f && input.uv.y > 0.0f)
        result = color;
    else
        result = input.color;
    
    if(_tileIndex == input.index)
    {
        if (input.uv2.x < 0.1f
        || input.uv2.x > 0.9f
        || input.uv2.y < 0.1f
        || input.uv2.y > 0.9f)
            result = float4(1, 0, 0, 1);
    }
    
    return result;
}