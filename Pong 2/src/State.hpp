#pragma once

class State
{
public:
	virtual ~State() = default;
	virtual void Update(float dt) = 0;
	virtual void Draw() = 0;
};