#include "Framework.h"
#include "String.h"

#include <iomanip>
#include <sstream>

void String::SplitString(vector<string>* result, string origin, string tok)	//2인자 문자열에서 3인자 문자열을 제외한 것을 1인자에 넣는다.
{
	result->clear();

	int cutAt = 0; //자를 위치
	while ((cutAt = (int)origin.find_first_of(tok)) != origin.npos)	//npos는 UINT의 마지막 값. 
	//origin안에 있는 tok의 위치를 계속 cutAt에 대입한다. 그걸로 뭘 하겠다는거야.
	//find_first_of(tok)이거 tok가 제일 처음으로 등장하는 위치를 반환해줘. 예를들어 tok으로 happy가 들어왔다면, h,a,p,y중에 제일 처음 만나는거의 위치 반환해줌. origin이 breakfast면, 젤 처음나오는게 3번째에 있는 a니까 3이 나옴.
	{
		if (cutAt > 0) //자르는 위치가 0보다 크다면
			result->push_back(origin.substr(0, cutAt));	//substring. 문자열 0 부터 cutAt갯수만큼 잘라오는거.
		//위의 경우 벡터에는, vector[0] : bre, vector[1] : kf; 이렇게 들어간다.
		origin = origin.substr(cutAt + 1);	//자르고 남은 문자열 origin에 다시 넣어줌. 후에 계속 반복.
	}

	if (origin.length() > 0) //자르고도 남은것이 잇다면
		result->push_back(origin.substr(0, cutAt));	//위의 경우 vector[2] : st. 이렇게 넣어준다.
}

void String::SplitString(vector<wstring>* result, wstring origin, wstring tok)
{
	result->clear();

	int cutAt = 0; //자를 위치
	while ((cutAt = (int)origin.find_first_of(tok)) != origin.npos)
	{
		if (cutAt > 0) //자르는 위치가 0보다 크다면
			result->push_back(origin.substr(0, cutAt));

		origin = origin.substr(cutAt + 1);
	}

	if (origin.length() > 0) //자르고도 남은것이 잇다면
		result->push_back(origin.substr(0, cutAt));
}

bool String::StartWith(string str, string comp)	//1인자 문자열 중에, 2인자 문자열이 들어가 있는 경우, true반환. 없거나 0번째 부터 시작하면 false반환.
{
	//npos no position 즉 없다는 소리
	wstring::size_type index = str.find(comp);	//str문자열에서 comp문자열이 처음으로 나오는 문자열의 위치(인덱스). 못 찾으면 npos반환함.
	if (index != wstring::npos && (int)index == 0)	//나오는 경우가 존재할 경우, 시작 위치가 0이 아닐 경우
		return true;

	return false;
}

bool String::StartWith(wstring str, wstring comp)
{
	wstring::size_type index = str.find(comp);
	if (index != wstring::npos && (int)index == 0)
		return true;

	return false;
}

bool String::Contain(string str, string comp)	//1인자 문자열 중에 2인자 문자열이 있는지 확인하기.
{
	size_t found = str.find(comp);	//1인자 문자열 중, 2인자 문자열이 뜨는 위치를 found에 저장.

	return found != wstring::npos;	//문자열 찾았으면 true, 아니면 false.
}

bool String::Contain(wstring str, wstring comp)
{
	size_t found = str.find(comp);

	return found != wstring::npos;
}

void String::Replace(string * str, string comp, string rep)	//1인자 문자열에서, 2인자 문자열을, 3인자 문자열로 치환해준다. Ctrl + H에서 치환하는 느낌.
{
	string temp = *str;

	size_t startPos = 0;	//찾기 시작할 위치.
	while ((startPos = temp.find(comp, startPos)) != wstring::npos)	//2인자 위치 부터 str배열에서 comp문자열을 계속 찾아나간다.
	{
		temp.replace(startPos, comp.length(), rep);	//temp의 1인자 위치부터, 2인자의 크기만큼 문자 갯수를 없애고, 그 자리를 3인자 문자열로 치환한다.
		startPos += rep.length();
	}

	*str = temp;

}

void String::Replace(wstring * str, wstring comp, wstring rep)
{
	wstring temp = *str;

	size_t startPos = 0;
	while ((startPos = temp.find(comp, startPos)) != wstring::npos)
	{
		temp.replace(startPos, comp.length(), rep);
		startPos += rep.length();
	}

	*str = temp;
}

string String::ToString(D3DXVECTOR3 vec3, int precision)
{
	string temp;
	stringstream stream1, stream2, stream3;
	stream1 << fixed << setprecision(precision) << vec3.x;	//fixed있으면 소수부분만 카운팅 함. 소숫점 precision째에서 반올림하라는거야.
	stream2 << fixed << setprecision(precision) << vec3.y;	//<<가 대입한다는 뜻이네. stringstream은 이렇게 대입하나봐.
	stream3 << fixed << setprecision(precision) << vec3.z;
	temp = "X : " + stream1.str() + " Y : " + stream2.str()	//그냥 문자열 넣는거다.
		+ " Z : " + stream3.str();
	return temp;
}

wstring String::ToWstring(D3DXVECTOR3 vec3, int precision)
{
	wstring temp;
	wstringstream stream1, stream2, stream3;
	stream1 << fixed << setprecision(precision) << vec3.x;
	stream2 << fixed << setprecision(precision) << vec3.y;
	stream3 << fixed << setprecision(precision) << vec3.z;
	temp = L"X : " + stream1.str() + L" Y : " + stream2.str()
		+ L" Z : " + stream3.str();
	return temp;
}

wstring String::ToWstring(string str)	//string을 wstring으로 바꾸기.
{
	wstring temp = L"";
	temp.assign(str.begin(), str.end());
	return temp;
}

string String::ToString(wstring str)	//wsting을 string으로 바꾸기.
{
	string temp = "";
	temp.assign(str.begin(), str.end());
	return temp;
}
