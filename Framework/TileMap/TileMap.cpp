#include "Framework.h"
#include "TileMap.h"
#include "TileSet.h"
#include "TileMap/Tile.h"
#include "Utilities/fileStream.h"
#include "Geometris/Rect.h"

TileMap::TileMap(uint width, uint height, uint spacing)
	: width(width), height(height), spacing(spacing)
{
	rock = new Texture2D(TexturePath + L"rock.png");


	uint mapSizeX = width * spacing;
	uint mapSizeY = height * spacing;
	mapBoundary.LT = Vector3(0, mapSizeY, 0);
	mapBoundary.RB = Vector3(mapSizeX, 0, 0);


	tileSet = TileSet::Get();
	PathFinder::Create();
	//srv = tileSet->tileSRV;	//타일맵 이미지에서 타일 하나를 가져오는거야.	

	GenerateTileMap();

	vertices.assign(4, VertexTile());

	vertices[0].position = Vector3(0, 0, 0);
	vertices[1].position = Vector3(0, (float)spacing, 0);
	vertices[2].position = Vector3((float)spacing, 0, 0);
	vertices[3].position = Vector3((float)spacing, (float)spacing, 0);

	vertices[0].uv2 = Vector2(0, 1);
	vertices[1].uv2 = Vector2(0, 0);
	vertices[2].uv2 = Vector2(1, 1);
	vertices[3].uv2 = Vector2(1, 0);

	indices = { 0,1,2,2,1,3 };
	
	VB = new VertexBuffer();
	VB->Create(vertices, D3D11_USAGE_DYNAMIC);

	IB = new IndexBuffer();
	IB->Create(indices, D3D11_USAGE_IMMUTABLE);

	VS = new VertexShader();
	VS->Create(ShaderPath + L"VertexTile.hlsl", "VS");

	PS = new PixelShader();
	PS->Create(ShaderPath + L"VertexTile.hlsl", "PS");

	IL = new InputLayout();
	IL->Create(VertexTile::descs, VertexTile::count, VS->GetBlob());

	WB = new WorldBuffer();
	world = Values::Identity;

	tb = new TileBuffer();
}

TileMap::~TileMap()
{
	SAFE_DELETE(tb);

	PathFinder::Delete();

	SAFE_DELETE(WB);

	SAFE_DELETE(IL);

	SAFE_DELETE(PS);
	SAFE_DELETE(VS);

	SAFE_DELETE(IB);
	SAFE_DELETE(VB);

	for (uint y = 0; y < height; y++)
	{
		SAFE_DELETE_ARRAY(tiles[y]);	//y에서 시작하는 배열이라 이렇게 지우면 되나봐.
	}
	SAFE_DELETE_ARRAY(tiles);

	SAFE_DELETE(rock);
}

void TileMap::Update()
{
	GetMousePos();
	if (Mouse::Get()->Down(0))
	{
		Tile* tile = GetTile(worldMPos);
		if (tile)
		{
			//tile->color = Values::Red;
			tile->SetStartUV(tileSet->selectedStartUV);
			tile->SetEndUV(tile->GetStartUV() + tileSet->selectedtexelTileSize);
			tile->SetIsWalkAble(true);
			tile->SetItem(tileSet->selectedItem);
			tile->SetspriteName(tileSet->selectedSpriteName);

			

			if (tile->GetItem() == NONE)
				tile->SetIsWalkAble(false);

			if (CheckDuplication(tileSet->selectedSpriteName) == false)
				usedDatas.push_back(tileSet->selectedSpriteName);
		}
	}
}

void TileMap::Render()
{
	VB->SetIA();
	IB->SetIA();
	IL->SetIA();
	DC->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	VS->SetShader();
	PS->SetShader();
	tb->SetPSBuffer(0);

	//drawindexed 여러번 할게.
	for (uint y = 0; y < height; y++)
	{
		for (uint x = 0; x < width; x++)
		{
			Tile& tile = tiles[y][x];

			D3D11_MAPPED_SUBRESOURCE subResource;
			DC->Map(VB->GetResource(), 0, D3D11_MAP_WRITE_DISCARD, 0, &subResource);
			
			for (VertexTile& v : vertices)
			{
				v.color = tile.GetColor();
				v.index = tile.GetIndex();
			}

			vertices[0].uv = Vector2(tile.GetStartUV().x, tile.GetEndUV().y);
			vertices[1].uv = tile.GetStartUV();
			vertices[2].uv = tile.GetEndUV();
			vertices[3].uv = Vector2(tile.GetEndUV().x, tile.GetStartUV().y);

			memcpy(subResource.pData, vertices.data(), sizeof(VertexTile) * VB->GetCount());
			DC->Unmap(VB->GetResource(), 0);

			D3DXMatrixTranslation(&world, tile.GetPosition().x, tile.GetPosition().y, tile.GetPosition().z);
			WB->SetWorld(world);
			WB->SetVSBuffer(0);	//이것도 넣어주네.

			//spriteData가 있는지 먼저 확인을 해줘야 해.
			if (tileSet->spriteMap.size() > 0)
			{
				//불러온 이미지가 있는지 확인
				if (tileSet->spriteMap.find(tile.GetspriteName()) != tileSet->spriteMap.end())
				{
					srv = tileSet->spriteMap.find(tile.GetspriteName())->second.sprite->GetSRV();
					DC->PSSetShaderResources(0, 1, &srv);
				}
			}

			DC->DrawIndexed(IB->GetCount(), 0, 0);
		}
	}
}

void TileMap::GenerateTileMap()
{
	if (width == 0 || height == 0 || spacing == 0)
	{
		assert(false);
		return;
	}

	uint index = 0;
	tiles = new Tile*[height];
	for (uint y = 0; y < height; y++)
	{
		tiles[y] = new Tile[width];
		for (uint x = 0; x < width; x++)
		{
			tiles[y][x].SetPosition(Vector3((float)(x*spacing), (float)(y*spacing), 0));
			tiles[y][x].SetColor(Values::GoodEye);
			tiles[y][x].SetIndex(index++);
		}
	}

	int rockCount = rand() % 10;
	int tempX = 0;
	int tempY = 0;
	int PosX = 0;
	int PosY = 0;
	for (int i = 0; i < rockCount; i++)
	{
		tempX = rand() % (WinMaxWidth / spacing);
		tempY = rand() % (WinMaxHeight / spacing);

		tiles[tempY][tempX].SetColor(Values::Black);

		if (tempX == 0)
			PosX = 0;
		else
			PosX = WinMaxHeight / spacing * tempX;
		if (tempY == 0)
			PosY = 0;
		else
			PosY = WinMaxHeight / spacing * tempY;
		cout << i << "	X: " << PosX << "  Y: " << PosY << endl;
		rocks.push_back(new Rect(Vector3(PosX, PosY, 0), Vector3(spacing, spacing, 1), 0));
		
	}
}

Tile * TileMap::GetTile(Vector3 worldMousePos)	//TODO:: 월드 마우스 좌표를 넣어주는데, 프로젝션된 마우스 좌표를 넣어줘야 함.
{
	uint x = (int)worldMousePos.x / spacing;
	uint y = (int)worldMousePos.y / spacing;

	return &tiles[y][x];
}

Vector3 TileMap::GetNextTilePos(Vector3 worldPos, Vector2 dir, OUT bool & bWalkable)
{
	int x = (int)(worldPos.x / spacing + dir.x);
	int y = (int)(worldPos.y / spacing + dir.y);

	if (x > (int)width - 1 || x< 0 || y>(int)height - 1 || y < 0)
		return GetTile(worldPos)->GetPosition();

	tb->SetTileIndex(GetTile(worldPos)->GetIndex());

	bWalkable = tiles[y][x].GetIsWalkAble();
	return tiles[y][x].GetPosition();
}

void TileMap::Build()
{
	for (uint y = 0; y < height; y++)
		for (uint x = 0; x < width; x++)
			tiles[y][x].Release();	//타일들 돌아다니면서 초기화

	int newX = 0, newY = 0;	//오프셋. 원점으로부터 얼마나 떨어져 있는지.
	Tile* child = nullptr;	//자식노드를 위한 임시변수.
	Tile* current = nullptr;	//현재 노드를 위한 임시변수.
	for (uint y = 0; y < height; y++)
	{
		for (uint x = 0; x < width; x++)
		{
			current = &tiles[y][x];
			//현재 노드로부터 위아래 돌면서 만들어줌
			for (int i = -1; i < 2; i++)
			{
				newY = y + i;
				for (int j = -1; j < 2; j++)
				{
					newX = x + j;
					if (newY > -1 && newY < (int)height && newX > -1 && newX < (int)width)	//타일 테두리에 있는 경우를 제외하고.
					{
						child = &tiles[newY][newX];
						if (child->GetIsWalkAble() == true && current != child && (newX == x || newY == y))
						{
							tiles[y][x].AddChild(make_pair(child, (float)spacing));	//가로 세로 이동비용이 똑같아서 1.0f로 해주는거
						}//if(current != child)
					}//if(newY..)
				}//for(j)
			}//for(i)
		}//for(x)
	}//for(y)

}

void TileMap::FindPath(Vector2 start, Vector2 end)
{
	vector<Tile*> path;

	bool result = PathFinder::Get()->GetPath(&tiles[0][0], &tiles[height - 1][width - 1], path);	//시작위치, 끝 위치.
 	if (result)
	{
		for (Tile* node : path)	//가야될 길을 초록색으로 바꾸는 작업.
			node->SetColor(Values::Green);
	}
}

void TileMap::GUI()
{
	if (ImGui::Button("Save", ImVec2(100, 40)))
		SaveTileDatas();
	if (ImGui::Button("Load", ImVec2(100, 40)))
		LoadTileDatas();	//매개변수 안 넣는 이유 알지? 함수를 그렇게 만들었잖아 일부러.
}

void TileMap::SaveTileDatas(wstring filePath)
{
	if (filePath.length() < 1)	//길이가 없는 경우에 저장하겠지?
	{
		function<void(wstring)> func = bind(&TileMap::SaveTileDatas, this, placeholders::_1);
		Path::SaveFileDialogWithoutExtension(L"",Path::TileMapDataFilter, L".\\", func, L"tileMap");
	}
	else
	{
		FileStream* write = new FileStream(String::ToString(filePath), FILE_STREAM_WRITE);

		write->Write(usedDatas.size());
		for (string str : usedDatas)
			write->WriteString(str);

		for (uint y = 0; y < height; y++)
			for (uint x = 0; x < width; x++)
				write->Write(&tiles[y][x]);
		
		SAFE_DELETE(write);
	}
}

void TileMap::LoadTileDatas(wstring filePath)
{
	if (filePath.length() < 1)
	{
		function<void(wstring)> func = bind(&TileMap::LoadTileDatas, this, placeholders::_1);
		Path::OpenFileDialog(L"", Path::TileMapDataFilter, L".\\", func, handle);
	}
	else
	{
		FileStream* read = new FileStream(String::ToString(filePath), FILE_STREAM_READ);
		
		uint size = read->Read<uint>();

		usedDatas.clear();
		for (int i = 0; i < size; i++)
		{
			usedDatas.push_back(read->ReadString());
			wstring tempPath = TileMapDataPath + String::ToWstring(usedDatas.back()) + L".sif";
			tileSet->OpenSpriteInfos(tempPath);
		}

		for (uint y = 0; y < height; y++)
			for (uint x = 0; x < width; x++)
				tiles[y][x] = read->ReadTile();

		SAFE_DELETE(read);
	}
}

void TileMap::GetMousePos()
{
	Vector3 mPos = Mouse::Get()->GetPosition();
	Camera::Get()->UnProjection(&worldMPos, mPos, Values::Identity);

}

bool TileMap::CheckDuplication(string str)
{
	vector<string>::iterator iter = usedDatas.begin();
	iter = find(usedDatas.begin(), usedDatas.end(), str);

	return iter != usedDatas.end();	//중복된 값을 찾으면ture, 못찾으면 false
}
