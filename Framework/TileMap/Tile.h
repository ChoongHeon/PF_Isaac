#pragma once

class Tile
{
	friend class PathFinder;		
public:
	Vector3 GetPosition() { return position; }
	void SetPosition(Vector3 position) { this->position = position; }

	Vector2 GetStartUV() { return startUV; }
	void SetStartUV(Vector2 startUV) { this->startUV = startUV; }

	Vector2 GetEndUV() { return endUV; }
	void SetEndUV(Vector2 endUV) { this->endUV = endUV; }

	Color GetColor() { return color; }
	void SetColor(Color color) { this->color = color; }

	string GetspriteName() { return spriteName; }
	void SetspriteName(string spriteName) { this->spriteName = spriteName; }

	float GetDistance(Tile* node);	//h값을 만드는 함수야. 멘하탄 거리로.

	float GetF() { return f; }

	void AddChild(pair<Tile*, float> child)
	{
		childs.push_back(child);
	}

	bool GetIsWalkAble() { return isWalkable; }
	void SetIsWalkAble(bool isWalkable) { this->isWalkable = isWalkable; }

	uint GetIndex() { return index; }
	void SetIndex(uint index) { this->index = index; }

	ItemDatas GetItem() { return item; }
	void SetItem(ItemDatas item) { this->item = item; }

	void Release()	//초기화 하는거야.
	{
		isOpen = isClose = false;
		f = g = h = 0.0f;
		childs.clear();
		childs.shrink_to_fit();
		parentNode = nullptr;
		color = Values::Black;
	}

private:
	Vector3 position = Values::ZeroVector;	//이동시킬 위치.
	Vector2 startUV = Vector2(0, 0);
	Vector2 endUV = Vector2(0, 0);
	Color color = Values::Black;
	uint index = -1;

	

	bool isWalkable = true;	//갈 수 있는지 없는지 만들어줄게..

	ItemDatas item = NONE;
	string spriteName = "";

	float f = 0.0f;
	float g = 0.0f;
	float h = 0.0f;

	bool isOpen = false;
	bool isClose = false;

	Tile* parentNode = nullptr;
	vector<pair<Tile*, float>> childs;	//타일마다 자식들을 다 넣을꺼야. float은 g값의 비용. 이 경우는 타일이라 다 똑같아.
};

class PathFinder : public SingletonBase<PathFinder>
{
public:
	friend class SingletonBase<PathFinder>;
	typedef pair<Tile*, float> ChildNode;

public:
	bool GetPath(Tile* start, Tile* end, vector<Tile*>& path);
	static void ReConstructPath(Tile* node, vector<Tile*>& path);	//부모노드 찾아가는 길. 거의 마지막에 하는 일
	
	void Clear();	//지워줘야지 다시 만들 수 있다.
private:
	PathFinder() = default;
	~PathFinder() = default;
private:
	vector<Tile*> openList;
	vector<Tile*> closeList;

	float limitTime = 10.0f;	//시간 넘어가면 길찾기 중단할게.
};