#pragma once

enum EFileStream : UINT
{
	FILE_STREAM_READ = 1U << 0,
	FILE_STREAM_WRITE = 1U << 1,
};

class Tile;

class FileStream
{
public:
	FileStream(string path, UINT flags);
	~FileStream();

	void Close();

	template <typename T, typename = typename enable_if<
		is_same<T, bool>::value ||
		is_same<T, char>::value ||
		is_same<T, byte>::value ||
		is_same<T, int>::value ||
		is_same<T, D3DXVECTOR3>::value ||
		is_same<T, D3DXVECTOR2>::value ||
		is_same<T, D3DXMATRIX>::value ||
		is_same<T, D3DXCOLOR>::value ||
		is_same<T, UINT>::value ||
		is_same<T, Tile>::value
	>::type>
		void Write(T value)
	{
		out.write(reinterpret_cast<const char*>(&value), sizeof(T));
	}

	template <typename T, typename = typename enable_if<
		is_same<T, bool>::value ||
		is_same<T, char>::value ||
		is_same<T, byte>::value ||
		is_same<T, int>::value ||
		is_same<T, D3DXVECTOR3>::value ||
		is_same<T, D3DXVECTOR2>::value ||
		is_same<T, D3DXMATRIX>::value ||
		is_same<T, D3DXCOLOR>::value ||
		is_same<T, UINT>::value
	>::type>
		void Read(T& value)
	{
		in.read(reinterpret_cast<char*>(&value), sizeof(T));	//2인자 크기 만큼 읽어오기.
	}

	template <typename T, typename = typename enable_if<
		is_same<T, bool>::value ||
		is_same<T, char>::value ||
		is_same<T, byte>::value ||
		is_same<T, int>::value ||
		is_same<T, D3DXVECTOR3>::value ||
		is_same<T, D3DXVECTOR2>::value ||
		is_same<T, D3DXMATRIX>::value ||
		is_same<T, D3DXCOLOR>::value ||
		is_same<T, UINT>::value
	>::type>
		T Read()
	{
		T value;
		Read(value);

		return value;
	}

	void WriteString(string value);
	string ReadString();

	void Write(Tile* tile);	//템플릿 함수랑 같은 이름이면 템플릿 없는데가 우선.
	void Read(Tile& value);
	class Tile ReadTile();

	void WriteItem(ItemDatas item);
	ItemDatas ReadItem();

private:
	ofstream out;
	ifstream in;

	UINT flags = 0;
	bool isOpen = false;

};