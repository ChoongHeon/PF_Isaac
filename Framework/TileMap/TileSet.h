#pragma once

struct TileData
{
	wstring tileName = L"";
	Vector2 tilePos = Vector2(0, 0);
	Vector2 tileSize = Vector2(0, 0);

	string tileItemName = "";
};

struct SpriteData
{
	Texture2D* sprite = nullptr;
	int tileXCount = 1;
	int tileYCount = 1;	//슬라이더로 할껀데 거긴 uint없어서 int자료형으로 할게
	Vector2 texelTileSize = Vector2(1, 1);
	vector<TileData> tileDatas;

	void CalculateTexelTileSize()
	{
		texelTileSize.x = 1 / (float)tileXCount;
		texelTileSize.y = 1 / (float)tileYCount;
	}
};


class TileSet : public SingletonBase<TileSet>
{
	friend class SingletonBase<TileSet>;
	friend class TileMap;	//타일맵에서 쓸꺼라서.
public:
	void GUI();

private:
	void CreateImageButton(pair<string, SpriteData> sprite);	//map 받아주는거.
	void OpenSpriteImage(wstring filePath = L"");
	void SaveSpriteInfos();
	void OpenSpriteInfos(wstring filePath = L"");

	TileSet();
	~TileSet();
private:
	unordered_map<string, SpriteData> spriteMap;

	Vector2 selectedStartUV = Vector2(0, 0);	//uv상에서 시작 지점.
	Vector2 selectedtexelTileSize = Vector2(0, 0);	//uv상에서 한 타일의 크기.
	string selectedSpriteName = "";	//어떤 이미지를 썼는지 기록하는거. 이걸로 unordered_map 이거 키 연관 할꺼야.

	ItemDatas selectedItem = NONE;
};