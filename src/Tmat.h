#pragma once
#include<vector>
#include<memory>
#include<stdexcept>
#include<string>

template <typename T = float>
class Tmat {
public:
	Tmat();
	~Tmat() = default;
	//create a Tmat
	explicit Tmat(const std::vector<size_t>& shape);
	explicit Tmat(std::initializer_list<size_t> shape);
	Tmat(const std::vector<size_t>& shape, const std::vector<T>& data);
	static Tmat zeros(const std::vector<size_t>& shape);
	static Tmat ones(const std::vector<size_t>& shape);
	//get the attributes
	const std::vector<size_t>& shape() const;
	size_t ndim() const;
	//get access to the elements
	template <typename... Args>
	T& at(Args... args);
	template <typename... Args>
	const T& at(Args... args) const;
	//print the Tmat
	std::string shape_to_str() const;

private:
	std::shared_ptr<std::vector<T>> data_ptr_;
	std::vector<size_t> shape_;
	std::vector<size_t> strides_;
	size_t size_;
	size_t offset_;
	void initShape(const std::vector<size_t>& shape);
};