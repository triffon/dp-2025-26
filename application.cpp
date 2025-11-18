#include <cstdlib>
#include <iostream>
#include <filesystem>

#include "library.h"

class container {
public:
	virtual int get_contents() const = 0;
	virtual void set_contents(int stuff) = 0;
	virtual ~container() {}
};

class container_decorator : public container {
public:
	static bool is_decorated(container* ptr) {
		return dynamic_cast<container_decorator*>(ptr) != nullptr;
	}
};

class box : public container {
	int stuff;
public:
	box(int stuff)
		: stuff(stuff)
	{		
	}

	int get_contents() const override {
		return stuff;
	}

	void set_contents(int stuff) override {
		this->stuff = stuff;
	}
};

class Tree {
	std::vector<Tree> children;
public:
	void addChild(Tree&& t) {
		children.push_back(std::move(t));
	}
};

class box_of_containers : public container {
	std::vector<container*> children;
public:
/*
	void add_child(container const& child) {
		children.push_back(child->clone());
	}
*/
	void add_child(container* child) {
		// !!!!
		children.push_back(child);
	}

	int get_contents() const override {
		int sum = 0;
		for(container* child : children)
			sum += child->get_contents();
		return sum;
	}

	void set_contents() override {
		throw std::logic_error("Cannot set contents of box of containers");
	}

};

class reporter : public container_decorator {
	container& target;

public:
	reporter(container& target)
		:target(target)
	{		
	}

	virtual int get_contents() const override{
		std::clog
			<< "Someone is requesting the contents of the box at 0x"
			<< this
			<< std::endl;

		return target.get_contents();
	}

	virtual void set_contents(int stuff) {
		std::clog
			<< "Someone is modifying the contents of the box at 0x"
			<< this
			<< std::endl;

		target.set_contents(stuff);
	}
};

class keeper : public container_decorator {
	container& target;
public:
	keeper(container& target)
		:target(target)
	{		
	}

	virtual int get_contents() const override{
		return target.get_contents();
	}

	virtual void set_contents(int stuff) {
		if(stuff > 100)
			throw std::out_of_range("Invalid value");

		target.set_contents(stuff);
	}
}

void user_of_containers(container& b)
{
	int i;
	std::cin >> i;
	b.set_contents(i);
}

int main()
{
	box b(42);
	
	reporter r(b);
	keeper k(r);
	
	user_of_containers(k);
}