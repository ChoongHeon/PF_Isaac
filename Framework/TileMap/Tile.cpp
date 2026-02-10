#include "Framework.h"
#include "Tile.h"

float Tile::GetDistance(Tile * node)	//a* 휴리스틱 추정치에 따라서 성능이 결정된다.
{
	float distX = abs(position.x - node->position.x);
	float distY = abs(position.y - node->position.y);

	return sqrtf(pow(distX, 2) + pow(distY, 2));
}

bool PathFinder::GetPath(Tile * start, Tile * end, vector<Tile*>& path)
{
	Clear();

	float elapsedTime = 0.0f;

	Tile* currentNode = nullptr;
	Tile* childNode = nullptr;

	float f = 0.0f, g = 0.0f, h = 0.0f;	//f,g,h들 여기서 계산해서 멤버에 넣어줄게.
	openList.push_back(start);	//시작 넣어줬어.
	start->isOpen = true;
	
	while (!openList.empty())	//여기서 못 찾으면 길 못 찾는거.
	{
		if (elapsedTime > limitTime) return false;
		
		sort(openList.begin(), openList.end(),	//옛날에 로또에서 한거.. 오름차순 그런거 해주는거.
			[](Tile* lhs, Tile* rhs) -> bool
		{	//람다는 익명 메서드야. 함수 이름이 없어 ㄷㄷ.
			return lhs->GetF() > rhs->GetF();	//참이면 왼쪽, 거짓이면 오른쪽 반환하는거야. 이렇게 하면 제일 작은게 오른쪽으로 온다. 그거 팝으로 출력할거. 벡터의 맨 앞에 있는거 보다 맨 뒤에 있는거 빼는게 더 쉬워서 이렇게 하는거야.
			//lhs가 rhs보다 앞에 올 조건
		});

		currentNode = openList.back();	//맨 뒤에 있는거 빼는거야.
		openList.pop_back();	//맨 뒤에 있는게 나간다는데?
		currentNode->isOpen = false;

		closeList.push_back(currentNode);	//openlist에서 뺀거 close에 넣어준거야.
		currentNode->isClose = true;

		if (currentNode == end)	//도착했다.
		{
			ReConstructPath(currentNode, path);
			return true;	//길을 찾았다.
		}

		//자식 노드들을 계산한다.
		for (ChildNode& child : currentNode->childs)
		{
			childNode = child.first;

			g = currentNode->g + child.second;

			if (childNode->isClose)
				continue;

			bool isCheck = true;
			isCheck &= childNode->isClose;
			isCheck &= childNode->g < g;
			//하나라도 false면 false다.
			if (isCheck)
				continue;	//for문 루프 맨 마지막으로 간다.

			h = childNode->GetDistance(end);
			f = g + h;

			childNode->f = f;
			childNode->g = g;
			childNode->h = h;
			childNode->parentNode = currentNode;

			if (!childNode->isOpen)
			{
				openList.push_back(childNode);	
				childNode->isOpen = true;
			}
			//continue 여기로 온다.
		}
		elapsedTime += Time::Delta();
	}

	return false;
}

void PathFinder::ReConstructPath(Tile * node, vector<Tile*>& path)
{
	Tile* parent = node->parentNode;
	path.push_back(node);

	while (parent != nullptr)
	{
		path.push_back(parent);
		parent = parent->parentNode;
	}
}

void PathFinder::Clear()
{
	openList.clear();	//비워준 다음에
	openList.shrink_to_fit();	//쪼그라 들게 하는거야. 이 경우는 0이겠지?

	closeList.clear();
	closeList.shrink_to_fit();
}
