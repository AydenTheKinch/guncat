#pragma once

// Base class for all behavior tree nodes
class BTNode
{
public:
	virtual ~BTNode() = default;
	virtual BT_STATUS tick(float elapsed_s, Entity &enemy, Entity &player) = 0;
};

// Decorator Node: Condition
class ConditionNode : public BTNode
{
private:
	std::shared_ptr<BTNode> child;
	std::function<bool(float elapsed_s, Entity &enemy, Entity &player)> condition;

public:
	ConditionNode(std::shared_ptr<BTNode> c, std::function<bool(float elapsed_s, Entity &enemy, Entity &player)> cond) :
		child(c), condition(cond)
	{}

	BT_STATUS tick(float elapsed_s, Entity &enemy, Entity &player) override
	{
		// check the condition
		if (condition(elapsed_s, enemy, player))
		{
			return child->tick(elapsed_s, enemy, player);
		}
		else
		{
			return BT_STATUS::FAILURE; // if condition not met, failure
		}
	}
};

// Composite Node: Sequence - keep going until everything is done in children
class SequenceNode : public BTNode
{
private:
	std::vector<std::shared_ptr<BTNode>> children;

public:
	// Variadic constructor
	template <typename... Children>
	SequenceNode(Children &&...childNodes) : children{std::forward<Children>(childNodes)...}
	{}

	BT_STATUS tick(float elapsed_s, Entity &enemy, Entity &player) override
	{
		// try to run all children in a tick
		for (auto &child : children)
		{
			child->tick(elapsed_s, enemy, player);
		}
		return BT_STATUS::SUCCESS;
	}
};

// Composite Node: Selector - keep going until first success
class SelectorNode : public BTNode
{
private:
	std::vector<std::shared_ptr<BTNode>> children;

public:
	// Variadic constructor
	template <typename... Children>
	SelectorNode(Children &&...childNodes) : children{std::forward<Children>(childNodes)...}
	{}

	BT_STATUS tick(float elapsed_s, Entity &enemy, Entity &player) override
	{
		for (auto &child : children)
		{
			BT_STATUS status = child->tick(elapsed_s, enemy, player);

			// failure is ignored; move on to next node in same tick
			if (status == BT_STATUS::SUCCESS)
			{
				return status;
			}
		}
		return BT_STATUS::FAILURE;
	}
};

// Leaf node
class ActionNode : public BTNode
{
private:
	std::function<BT_STATUS(float elapsed_s, Entity &enemy, Entity &player)> action;

public:
	ActionNode(std::function<BT_STATUS(float elapsed_s, Entity &enemy, Entity &player)> func) : action(func) {}

	BT_STATUS tick(float elapsed_s, Entity &enemy, Entity &player) override
	{
		return action(elapsed_s, enemy, player);
	}
};
