//파일 추가 > HLSL에서 만들어주었다.
//.hlsl = high level shader language 라는 뜻이야. shading program 하는 언어라는 뜻이야 걍. 기본문법은 C랑 비슷해.
//도구 > 확장 및 업데이트 > 온라인 > hlsl 검색 > 다운로드

//여기서 일어나는 일은 크게 신경 안써도 괜찮아.
struct VertexInput
{
	float4 position : POSITION0;	//POSITION이 시멘틱 이름이다. 시멘틱은 다음에..간단하게 shader에 정점데이터를 넣잖아? 그거의 별명?
    //(1, 0, 0)은 위치도 될 수 있고, 벡터도 될 수 있잖아. 그래서 뒤에 하나를 추가 함으로써 그걸 구별해주는거야. (1, 0, 0, 0) 맨 뒤가 0이면 벡터래. 1이면 위치고.
	float4 color : COLOR0;
	
};

struct PixelInput
{
	float4 position : SV_POSITION0;
	float4 color : COLOR0;
};

//들어오는걸 받을 수 있게 선언을 해 주어야 해.
cbuffer WorldBuffer : register(b0) //자료형이 cbuffer. //(b0)이 slot이야. 몇 번째 slot에 연결을 할 건지 물어보는거야. VSSetConstantBuffers()여기 인자랑 맞춰주면 될듯.
                                     //이 경우는 0 번째. 알파벳은 고유식별 아이디. cbuffer은 b랑 연결할거야. 슬롯은 13까지 최대 14개 가능.
{
    matrix _world;
}

cbuffer ViewProjection : register(b1) //자료형이 cbuffer. //(b0)이 slot이야. 몇 번째 slot에 연결을 할 건지 물어보는거야. VSSetConstantBuffers()여기 인자랑 맞춰주면 될듯.
                                     //이 경우는 0 번째. 알파벳은 고유식별 아이디. cbuffer은 b랑 연결할거야. 슬롯은 13까지 최대 14개 가능.
{
    matrix _view;
    matrix _proj;
}

PixelInput VS(VertexInput input)	//PixelInput이 앞에 있으니 반환형. 위에 정의된걸로 반환 해줘. 여기가 파이프라인에서 VS부분.
{
	PixelInput output;

    //여기서 공간변환을 해준다.
    //해당 공간으로 이동된 위치벡터 = 위치벡터 * 공간행렬    //이 경우에는 input.position이 위치벡터, 공간행렬은 위에 cbuffer에 있는거.
    output.position = mul(input.position, _world);  //1인자 : 정점을 찍어준 위치. local 좌표야. 2인자 : world행렬. 곱한걸 output.position에 넣어준거야.
    output.position = mul(output.position, _view);  //이번엔 월드 공간에 있던게 카메라 공간으로 이동한거야.
    output.position = mul(output.position, _proj);  //여기까지 한게 NDC좌표계야.
    /*
    x축으로 10만큼 이동시켰더니 이상한게 출력됐다. 왜 그럴까?
    행 우선 행렬이라 그래. 11 12 13 14 이런거.. 근데 Shader에서 쓰는건 열 우선 행렬이야. 11 이런식으로 돼있어. 이런걸 전치되었다고 말한다.
    그래서 다시 전치시켜주면 되는데 방법 2가지야.                                       12
                                                                                     13
                                                                                     14
    */
	output.color = input.color;

	return output;
}

float4 PS(PixelInput input) : SV_Target	// 여기가 파이프라인에서 PS부분.
{
	return input.color;
}


