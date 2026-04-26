#include <memory>
#include <stack>
#include "State.hpp"

class StateManager
{
public:
	static StateManager& Get()
	{
		static StateManager instance;
		return instance;
	}
	void ChangeState(std::unique_ptr<State> newState)
	{
		m_activeState = std::move(newState);
	}

	void Update(float dt)
	{
		if (m_activeState)
		{
			m_activeState->Update(dt);
		}	
	}

	void Draw()
	{
		if (m_activeState)
		{
			m_activeState->Draw();
		}
	}
private:
	StateManager() = default;
	std::unique_ptr<State> m_activeState;
};