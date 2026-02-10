#include "Framework.h"
#include "Path.h"

bool Path::ExistFile(string path)	//string형일 경우 wstring형으로 바꾸기.
{
	return ExistFile(String::ToWstring(path));
}

bool Path::ExistFile(wstring path)
{
	DWORD fileValue = GetFileAttributes(path.c_str());	//파일이 읽기전용인지 쓰기전용인지 등등 이런 속성들 읽어보는거. 파일 없으면 -1 반환.
	
	return fileValue < 0xFFFFFFFF;	//파일이 존재하면 fileValue 무조건 -1보다 큰데 왜 비교연산자 저렇게 썼지? 이러면 무조건 false나오는데. 아 이거 UINT라 -1 하면 최대 수 나온데..ㅎㅎ
}

bool Path::ExistDirectory(string path)	//string형일 경우 wstring형으로 바꾸기.
{
	return ExistDirectory(String::ToWstring(path));
}

bool Path::ExistDirectory(wstring path)
{
	DWORD attribute = GetFileAttributes(path.c_str());	//파일이 읽기전용인지 쓰기전용인지 등등 이런 속성들 읽어보는거. 파일 없으면 -1 반환.

	BOOL temp = (attribute != INVALID_FILE_ATTRIBUTES &&	//파일이 존재하고, 
		(attribute & FILE_ATTRIBUTE_DIRECTORY));	//폴더일 경우에만 true 대입. 비트연산 쓰면 전혀 다른 결과도 초래하지 않나? 만약 0001 0100 이라면.. 근데 얜 0001 0000이네.


	return temp == TRUE;	//참이면 참 반환. 왜 굳이 이렇게 한거지? TRUE, FALSE와 true, false의 차이는 전자는 매크로 정수형이라는거야. 후자는 불형.
}

string Path::Combine(string path1, string path2)
{
	return path1 + path2;	//1, 2인자 문자열 붙이기.
}

wstring Path::Combine(wstring path1, wstring path2)
{
	return path1 + path2;
}

string Path::Combine(vector<string> paths)	//벡터 배열 안에의 문자열 다 합치기.
{
	string temp = "";
	for (string path : paths)
		temp += path;

	return temp;
}

wstring Path::Combine(vector<wstring> paths)
{
	wstring temp = L"";
	for (wstring path : paths)
		temp += path;

	return temp;
}

string Path::GetDirectoryName(string path)	//경로반환
{
	String::Replace(&path, "\\", "/");	//path문자열에서 \\를 다 /로 바꾸기.
	size_t index = path.find_last_of('/');	//path문자열에서 마지막으로 '/' 뜨는곳 찾기.

	return path.substr(0, index + 1);	//파일의 경로 반환. (/)까지.
}

wstring Path::GetDirectoryName(wstring path)
{
	String::Replace(&path, L"\\", L"/");
	size_t index = path.find_last_of('/');

	return path.substr(0, index + 1);
}

string Path::GetExtension(string path)	//파일의 확장자 반환
{
	String::Replace(&path, "\\", "/");	//path문자열에서 \\를 다 /로 바꾸기.
	size_t index = path.find_last_of('.');	//path문자열에서 마지막으로 '.' 뜨는곳 찾기.

	return path.substr(index + 1, path.length());	//파일의 확장자 반환. image.jpg 있으면 jpg출력 하는 것 같다.
}

wstring Path::GetExtension(wstring path)
{
	String::Replace(&path, L"\\", L"/");
	size_t index = path.find_last_of('.');

	return path.substr(index + 1, path.length());
}

string Path::GetFileName(string path)	//파일명 반환
{
	String::Replace(&path, "\\", "/");	//path문자열에서 \\를 다 /로 바꾸기.
	size_t index = path.find_last_of('/');	//path문자열에서 마지막으로 '\' 뜨는곳 찾기.

	return path.substr(index + 1, path.length());	//파일명 반환.
}

wstring Path::GetFileName(wstring path)
{
	String::Replace(&path, L"\\", L"/");
	size_t index = path.find_last_of('/');

	return path.substr(index + 1, path.length());
}

string Path::GetFileNameWithoutExtension(string path)	//확장자 없이 파일 이름만 반환.
{
	string fileName = GetFileName(path);	//파일이름 대입

	size_t index = fileName.find_last_of('.');	//파일이름에서 .뜨는곳 인덱스 대입
	return fileName.substr(0, index);	//파일이름 반환. Image.jpg에서 Image까지만 반환하는 것 같다.
}

wstring Path::GetFileNameWithoutExtension(wstring path)
{
	wstring fileName = GetFileName(path);

	size_t index = fileName.find_last_of('.');
	return fileName.substr(0, index);
}

const WCHAR* Path::ImageFilter = L"Image\0*.png;*.bmp;*.jpg";
const WCHAR* Path::ShaderFilter = L"HLSL file\0*.hlsl";
const WCHAR* Path::TextFilter = L"Text file\0*.txt";
const WCHAR* Path::TileMapDataFilter = L"TileMapData file\0*.tilemap";
const WCHAR* Path::SpriteInfoFilter = L"SpriteInfoData file\0*.sif";	//.sif 아무렇게 만든거야
const WCHAR* Path::SpriteFilter = L"Sprite file\0*.png;*.bmp;*.jpg;*.json";

void Path::OpenFileDialog(wstring file, const WCHAR* filter, wstring folder, function<void(wstring)> func, HWND hwnd)
{
	WCHAR name[255];
	wcscpy_s(name, file.c_str());	//1인자에 2인자 문자열을 복사한다.

	wstring tempFolder = folder;

	OPENFILENAME ofn;	//파일 열기 공통 대화상자의 초기값 지정.
	ZeroMemory(&ofn, sizeof(OPENFILENAME));
	ofn.lStructSize = sizeof(OPENFILENAME);	//사이즈
	ofn.hwndOwner = hwnd;
	ofn.lpstrFilter = filter;	//파일 형식 콤보 박스에 나타낼 필터들이며 널 문자를 기준으로 "파일 형식\0필터"와 같이 기술한다. 이거 저장형식 말하는거야.
	ofn.lpstrFile = name;	//파일 저장할 때 쓰는 이름 있잖아. 첨에 이걸로 뜬다.
	ofn.lpstrFileTitle = L"불러오기";	//파일 이름 돌려받기 위한 버퍼 제공.
	ofn.nMaxFile = 255;	//lpstrFile 멤버의 길이.
	ofn.lpstrInitialDir = tempFolder.c_str();	//파일 찾기를 시작할 디렉토리 제공.
	ofn.Flags = OFN_NOCHANGEDIR;	//사용자가 파일 선택을 위해 디렉토리를 변경하더라도 현재 디렉토리는 원래대로 유지한다.

	if (GetOpenFileName(&ofn) == TRUE)	//사용자가 확인(OK) 버튼을 눌러 파일을 선택했으면 0이 아닌 값이 리턴되며 파일 선택을 취소했거나 에러가 발생했으면 0이 리턴된다.
	{
		if (func != NULL)
		{
			wstring loadName = name;
			String::Replace(&loadName, L"\\", L"/");	//1인자 문자열 중 2인자를 3인자로 치환.

			func(loadName);	//?
		}
	}
}

void Path::SaveFileDialog(wstring file, const WCHAR* filter, wstring folder, function<void(wstring)> func, HWND hwnd)
{
	WCHAR name[255];
	wcscpy_s(name, file.c_str());

	wstring tempFolder = folder;
	
	OPENFILENAME ofn;
	ZeroMemory(&ofn, sizeof(OPENFILENAME));
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = hwnd;
	ofn.lpstrFilter = filter;
	ofn.lpstrFile = name;
	ofn.lpstrFileTitle = L"저장하기";
	ofn.nMaxFile = 255;
	ofn.lpstrInitialDir = tempFolder.c_str();
	ofn.Flags = OFN_NOCHANGEDIR;

	if (GetSaveFileName(&ofn) == TRUE)	//'다른이름으로 저장' 창 여는거 같은데?
	{
		if (func != NULL)
		{
			wstring saveName = name;
			String::Replace(&saveName, L"\\", L"/");

			func(saveName);
		}
	}
}

void Path::SaveFileDialogWithoutExtension(wstring file, const WCHAR * filter, wstring folder, function<void(wstring)> func, wstring ext)
{
	WCHAR name[255];
	wcscpy_s(name, file.c_str());

	wstring tempFolder = folder;

	OPENFILENAME ofn;
	ZeroMemory(&ofn, sizeof(OPENFILENAME));
	ofn.lStructSize = sizeof(OPENFILENAME);
	ofn.hwndOwner = handle;	//전역변수라 handle가능.
	ofn.lpstrFilter = filter;
	ofn.lpstrFile = name;
	ofn.lpstrFileTitle = L"저장하기";
	ofn.nMaxFile = 255;
	ofn.lpstrInitialDir = tempFolder.c_str();
	ofn.Flags = OFN_NOCHANGEDIR;

	if (GetSaveFileName(&ofn) == TRUE)	//'다른이름으로 저장' 창 여는거 같은데?
	{
		if (func != NULL)
		{
			wstring saveName = name;
			String::Replace(&saveName, L"\\", L"/");
			wstring fileName = GetFileNameWithoutExtension(saveName);
			wstring directory = GetDirectoryName(saveName);

			saveName = directory + fileName + L"." + ext;	//저장될 경로
			func(saveName);
		}
	}
}

void Path::GetFiles(vector<string>* files, string path, string filter, bool bFindSubFolder)	//string일 경우 wstring으로 바꾸어 함수 호출한다.
{
	vector<wstring> wFiles;
	wstring wPath = String::ToWstring(path);	//wstring으로 변환.
	wstring wFilter = String::ToWstring(filter);	//wstring으로 변환.

	GetFiles(&wFiles, wPath, wFilter, bFindSubFolder);	////wstring을 인자로 받는 함수 호출.

	for (wstring str : wFiles)
		files->push_back(String::ToString(str));	//벡터에 String자료형으로 저장.
}

//path : ../Temp/
//filter : *.txt
void Path::GetFiles(vector<wstring>* files, wstring path, wstring filter, bool bFindSubFolder)
{
	wstring file = path + filter;

	WIN32_FIND_DATA findData;	//FindFistFile와 FindNextFile같이 파일 정보를 넘겨주는 함수와 호환된다.
	HANDLE handle = FindFirstFile(file.c_str(), &findData);	//1인자 파일 이름을 찾는 것.
	if (handle != INVALID_HANDLE_VALUE)	//찾았다면,
	{
		do
		{
			if (findData.dwFileAttributes == FILE_ATTRIBUTE_DIRECTORY)	//폴더일 경우
			{
				if (bFindSubFolder == true && findData.cFileName[0] != '.')	//하위폴더가 있고, 파일 이름이 공백이 아닐 경우
				{
					wstring folder = path + wstring(findData.cFileName) + L"/";	//폴더 이름 추가.
					GetFiles(files, folder, filter, bFindSubFolder);	//다시 실행.
				}
			}
			else //해당 경로에 속성이 폴더가 아닐때. 즉 파일일때
			{
				wstring fileName = path + wstring(findData.cFileName);	//파일 이름 추가.
				files->push_back(fileName);	//벡터에 넣어둠.
			}
		} while (FindNextFile(handle, &findData));	//FindFirstFile에서 얻은 첫번째 검색을 바탕으로 2~n번째 파일을 찾는다면 계속 실행.
		FindClose(handle);	//파일을 찾는 handle을 끝내는거
	}
}

void Path::CreateFolder(string path)
{
	CreateFolder(String::ToWstring(path));
}

void Path::CreateFolder(wstring path)	//폴더 만들기.
{
	if (ExistDirectory(path) == false)	//폴더가 존재하지 않는다면,
		CreateDirectory(path.c_str(), NULL);	//1인자 이름으로 만들게.
}

void Path::CreateFolders(string path)
{
	CreateFolders(String::ToWstring(path));
}

void Path::CreateFolders(wstring path)
{
	String::Replace(&path, L"\\", L"/");	//1인자 문자열의 '\\'를 다 '/'로 바꾸고,

	vector<wstring> folders;
	String::SplitString(&folders, path, L"/");	//그 '/'를 없애고 1인자에 넣어줌.

	wstring temp = L"";
	for (wstring folder : folders)
	{
		temp += folder + L"/";

		CreateFolder(temp);	//폴더 만들기.
	}
}
