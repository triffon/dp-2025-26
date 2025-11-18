#include <cstdlib>
#include <iostream>
#include <filesystem>
#include <map>

#include "library.h"

class container {
public:
	virtual int get_contents() const = 0;
	virtual void set_contents(int stuff) = 0;
	virtual void print(int stuff) const = 0;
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
	std::string color;
public:
	box(int stuff, std::string const& color)
		: stuff(stuff), color(color)
	{		
	}

	int get_contents() const override {
		return stuff;
	}

	void set_contents(int stuff) override {
		this->stuff = stuff;
	}

	virutal void print(int stuff) const override {
		std::cout << "I am a " << color << " box with " << get_contents() << " inside\n";
	}
};

class mini_box : public container {
	str::string color;
public:
	mini_box(std::string const& color)
		: color(color) {		
	}

	virtual void print(int stuff) const {
		std::cout << "I am a " << color << " mini box with a " << stuff << " inside\n";
	}

	int get_contents() override {
		throw std::logic_error("mini box does not store its contents");
	}

	void set_contents(int stuff) override {
		throw std::logic_error("contents of mini box cannot be changed");
	}
}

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

	virtual void print(int stuff) const override {
		std::cout << "I am a box of containers with " << get_contents() << "total things inside\n";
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

	virtual void print(int stuff) const override {
		std::cout << "I am a reporter of";
		target.print(int stuff);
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

	virtual void print(int stuff) const override {
		std::cout << "I am a keeper of";
		target.print(int stuff);
	}

}

void user_of_containers(container& b)
{
	int i;
	std::cin >> i;
	b.set_contents(i);
}

class mini_box_factory {
	std::map<std::string, mini_box*> mini_box_pool;
public:
	// !!!
	mini_box* getMiniBox(std::string const& color) const {
		if (!mini_box_pool.contains(color))
			mini_box_pool[color] = new mini_box(color);
		return mini_box_pool[color];
	}
};

int main()
{
	box b(42);
	
	reporter r(b);
	keeper k(r);
	
	user_of_containers(k);

	mini_box_factory factory;
	std::vector<container*> containers;
	for(int i = 1; i <= 100; i++) {
		containers.push_back(mini_box_factory.get_mini_box(i % 2 == 0 ? "red" : "blue"));			
	}

	for(int i = 1; i <= 100; i++)
		containers->print(i);
}