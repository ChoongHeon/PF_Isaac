#pragma once

class Tile;

class TileBuffer : public ShaderBuffer
{
public:
	TileBuffer() : ShaderBuffer(&data, sizeof(Struct))
	{

	}

	void SetTileIndex(uint index) { data.tileIndex = index; }

		struct Struct
	{
		uint tileIndex = -1;
		Vector3 dummy;
	};
private:
	Struct data;

};

class TileMap
{
public:
	TileMap(uint width, uint height, uint spacing);
	~TileMap();
	
	void Update();
	void Render();

	void SetSRV(ID3D11ShaderResourceView* srv) { this->srv = srv; }
	
	void GenerateTileMap();
	Tile* GetTile(Vector3 worldMousePos);
	Vector3 GetNextTilePos(Vector3 worldPos, Vector2 dir, OUT bool& bWalkable);		//OUT : 표시만 해주는 것.  bool& bWalkable이 출력전용 매개변수라는 것을 알려주는 것 뿐(주석이라고 생각.)

	void Build();	//자식노드 추가해주는 함수
	void FindPath(Vector2 start, Vector2 end);	//길찾는 함수

	void GUI();

	void SaveTileDatas(wstring filePath = L"");
	void LoadTileDatas(wstring filePath = L"");

	RectEdge* GetMapBoundary() { return &mapBoundary; }

	void GetMousePos();

	bool CheckDuplication(string str);

	bool GetIsCleared() { return isCleared; }
	void SetIsCleared(bool isCleared) { this->isCleared = isCleared; }

private:
	uint width = 0;	//타일 가로
	uint height = 0;	//타일 세로
	uint spacing = 0;	//타일 한 칸의 크기

	uint vertexCount = 0;	//정점의 갯수
	uint indexCount = 0;	//정점의 위치

	vector<VertexTile> vertices;
	VertexBuffer* VB = nullptr;

	vector<UINT> indices;
	IndexBuffer* IB = nullptr;

	VertexShader* VS = nullptr;
	PixelShader* PS = nullptr;

	InputLayout* IL = nullptr;

	WorldBuffer* WB = nullptr;
	D3DXMATRIX world, S, R, T;

	D3DXVECTOR3 position;
	D3DXVECTOR3 size;
	float rotation;

	ID3D11ShaderResourceView* srv = nullptr;
	class Tile** tiles = nullptr;

	class TileSet* tileSet = nullptr;

	RectEdge mapBoundary;
	Vector3 worldMPos = Values::ZeroVector;

	vector<string> usedDatas;

	TileBuffer* tb = nullptr;

	Texture2D* rock = nullptr;

	vector<class Rect*> rocks;

	bool isCleared = false;
};