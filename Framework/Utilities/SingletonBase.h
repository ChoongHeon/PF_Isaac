#pragma once
//타입이 다 다르니 템플릿 쓸거야.

template <typename T>
class SingletonBase	//싱글턴 대표적인 함수 3개. Create, Delete, Get
{
public:
	static void Create()
	{
		if (instance == nullptr)
			instance = new T();
	}
	static void Delete()
	{
		delete(instance);	//SAFE_DELETE해도 되는데 컴파일된 헤더 추가하기 귀찮으니 걍 delete썼다.
		instance = nullptr;
	}
	static T* Get()
	{
		return instance;
	}
protected:

	static T* instance;	//원래 클래스 외부에서 정의하는건데 cpp파일도 없고 해서 걍 여기 밑에다가 할게

};

template<typename T>
T* SingletonBase<T>::instance = nullptr;	//템플릿일땐 이렇게 초기화 하는거야.