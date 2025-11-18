#include <cstdlib>
#include <iostream>
#include <filesystem>
#include <map>

#include "library.h"

class container_impl {
	virtual int get_contents() const = 0;
	virtual void set_contents(int stuff) = 0;
	virtual void print(int stuff) const = 0;
	virtual ~container_impl() { }
};

class container {
	container_impl* impl;
public:
	container(container_impl* impl = nullptr) : impl(impl) {}
	void change_impl(container_impl* impl) { this->impl = impl; }
	virtual void print_contents() {
		std::cout << "My contents is: " << impl->get_contents() << "\n";
	}
	virtual void increase_contents(int incr) {
		impl->set_contents(impl->get_contents() + incr);
	}
	virtual void print(int stuff) const {
		impl->print(stuff);
	}
	virtual ~container() {}
};

class labeled_container : public container {
private:
	std::string label;
public:
	labeled_container(container_impl* impl, std::string const& label) : continer(impl), label(label) {}
	virtual std::string get_label() const {
		return label;
	}
	virtual void print(int stuff) const override {
		contaner::print(stuff);
		std::cout << "Label: " << get_label() << "\n";
	}
	void print_labeled_contents() const {
		std::cout << "[" << get_label() << "] ";
		print_contents();
	}
};

class container_decorator : public container_impl {
public:
	static bool is_decorated(container_impl* ptr) {
		return dynamic_cast<container_decorator*>(ptr) != nullptr;
	}
};

class box : public container_impl {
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

class mini_box : public container_impl {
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

class box_of_containers : public container_impl {
	std::vector<container_impl*> children;
/* може и std::vector<container*> children; ако ни е достатъчен интерфейсът на container */

public:
/*
	void add_child(container const& child) {
		children.push_back(child->clone());
	}
*/
	void add_child(container_impl* child) {
		// !!!!
		children.push_back(child);
	}

	int get_contents() const override {
		int sum = 0;
		for(container_impl* child : children)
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
	container_impl& target;

public:
	reporter(container_impl& target)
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
	container_impl& target;
public:
	keeper(container_impl& target)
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
	b.increase_contents(i);
	b.print_contents();
}

void user_of_labeled_containers(labeled_container& b)
{
	b.increase_contents(10);
	b.print_labeled_contents();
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
	
	container bc(&b);

	box b2(100);

	keeper k2(b2);
	reproted r2(k2);
	labeled_conainter labeled_box(&r2, "b2");

	user_of_containers(bc);
	user_of_containers(labeled_box);
	user_of_labeled_containers(labeled_box);

	mini_box_factory factory;
	std::vector<container*> containers;
	for(int i = 1; i <= 100; i++) {
		containers.push_back(container(mini_box_factory.get_mini_box(i % 2 == 0 ? "red" : "blue")));			
	}

	for(int i = 1; i <= 100; i++)
		containers->print(i);
}