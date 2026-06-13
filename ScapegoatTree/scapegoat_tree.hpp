#pragma once

#include <initializer_list>
#include <vector>
#include <queue>
#include <span>
#include <concepts>
#include <cstddef>

template <std::totally_ordered ValueType>
class scapegoat_tree
{
private:

	struct Node
	{
		ValueType m_value;
		std::size_t m_size = 0;
		Node* m_parent = nullptr;
		Node* m_left = nullptr;
		Node* m_right = nullptr;
	};

public:

	// CONSTRUCTORS
	
	scapegoat_tree() noexcept
		: m_root{ nullptr }
	{
	}

	scapegoat_tree(std::initializer_list<ValueType> values)
		: scapegoat_tree{}
	{
		for (const ValueType& value : values)
			insert(value);
	}

	scapegoat_tree(scapegoat_tree&& other) noexcept
		: m_root{other.m_root}
	{
		other.m_root = nullptr;
	}

	auto& operator=(scapegoat_tree&& other) noexcept
	{
		if (this != &other)
		{
			clear();
			m_root = other.m_root;
			other.m_root = nullptr;
		}

		return *this;
	}

	~scapegoat_tree()
	{
		clear();
	}

	scapegoat_tree(const scapegoat_tree&) = delete;
	auto& operator=(const scapegoat_tree&) = delete;

	// METHODS

	std::vector<ValueType> to_vector() const
	{
		std::vector<ValueType> output;
		output.reserve(m_root ? m_root->m_size : 0);

		auto func = [&](this const auto& self, const Node* node) -> void {
			if (node)
			{
				self(node->m_left);
				output.emplace_back(node->m_value);
				self(node->m_right);
			}
		};
		func(m_root);
		
		return output;
	}

	void insert(const ValueType& value)
	{
		if (m_root)
		{
			Node* node = m_root;
			while (true)
			{
				if (value < node->m_value)
				{
					if (!node->m_left)
					{
						node->m_left = new Node;
						node->m_left->m_parent = node;
						node = node->m_left;
						break;
					}
					else
						node = node->m_left;
				}
				else if (value > node->m_value)
				{
					if (!node->m_right)
					{
						node->m_right = new Node;
						node->m_right->m_parent = node;
						node = node->m_right;
						break;
					}
					else
						node = node->m_right;
				}
				else
					return;
			}

			Node* scapegoat = nullptr;

			node->m_value = value;
			while (true)
			{
				if (!node)
					break;

				++node->m_size;

				if (!scapegoat
					&& ((node->m_left && (node->m_left->m_size > s_alpha * node->m_size))
					     || (node->m_right && (node->m_right->m_size > s_alpha * node->m_size))))
					scapegoat = node;

				node = node->m_parent;
			}

			if (scapegoat)
			{
				std::vector<Node*> scapegoatSubtree;
				scapegoatSubtree.reserve(scapegoat->m_size);

				auto buildVector = [&](this const auto& self, Node* node) -> void {
					if (node)
					{
						self(node->m_left);
						scapegoatSubtree.push_back(node);
						self(node->m_right);
					}
				};

				buildVector(scapegoat);

				auto buildTree = [](this const auto& self, std::span<Node*> nodes) -> Node* {
					if (nodes.empty())
						return nullptr;

					const std::size_t middle = nodes.size() / 2;

					std::span<Node*> leftNodes(nodes.begin(), nodes.begin() + middle),
									 rightNodes(nodes.begin() + middle + 1, nodes.end());

					Node* node = new Node;
					node->m_value = nodes[middle]->m_value;
					
					node->m_left = self(leftNodes);
					if (node->m_left)
						node->m_left->m_parent = node;

					node->m_right = self(rightNodes);
					if (node->m_right)
						node->m_right->m_parent = node;

					node->m_size = 1 + (node->m_left ? node->m_left->m_size : 0)
								   + (node->m_right ? node->m_right->m_size : 0);

					return node;
				};

				Node* replaceScapegoat = buildTree(scapegoatSubtree);

				if (scapegoat->m_parent)
				{
					if (scapegoat->m_parent->m_left == scapegoat)
						scapegoat->m_parent->m_left = replaceScapegoat;
					else
						scapegoat->m_parent->m_right = replaceScapegoat;
				}
				else
					m_root = replaceScapegoat;

				replaceScapegoat->m_parent = scapegoat->m_parent;
				DeleteTree(scapegoat);
			}
		}
		else
		{
			m_root = new Node;
			m_root->m_value = value;
			++m_root->m_size;
		}
	}

	bool contains(const ValueType& value) const
	{
		return Find(value);
	}

	void clear()
	{
		auto func = [](this const auto& self, Node* node) -> void {
			if (node)
			{
				self(node->m_left);
				self(node->m_right);
				delete node;
			}
			};

		func(m_root);
		m_root = nullptr;
	}

	std::size_t size() const noexcept
	{
		return m_root ? m_root->m_size : 0;
	}

	bool empty() const noexcept
	{
		return !m_root;
	}

private:

	Node* Find(const ValueType& value)
	{
		Node* node = m_root;

		while (node)
		{
			if (value < node->m_value)
				node = node->m_left;
			else if (value > node->m_value)
				node = node->m_right;
			else
				break;
		}
		return node;
	}

	const Node* Find(const ValueType& value) const
	{
		const Node* node = m_root;

		while (node)
		{
			if (value < node->m_value)
				node = node->m_left;
			else if (value > node->m_value)
				node = node->m_right;
			else
				break;
		}
		return node;
	}

	static void DeleteTree(Node* node)
	{
		if (node)
		{
			DeleteTree(node->m_left);
			DeleteTree(node->m_right);
			delete node;
		}
	}

	static constexpr double s_alpha = 2.0 / 3;
	Node* m_root;
};