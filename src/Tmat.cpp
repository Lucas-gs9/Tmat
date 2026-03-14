#include "utils.h"

template <typename T>
Tmat<T>::Tmat() :shape_{}, strides_{}, size_{ 0 }, 
	offset_{ 0 }, data_ptr_{ std::make_shared<std::vector<T>>() } {}

template <typename T>
void Tmat<T>::initShape(const std::vector<size_t>& shape) {
	shape_ = shape;
	size_t ndim = shape.size();
	if (ndim == 0) {
		size_ = 0;
		strides_.clear();
		return;
	}
	strides_.resize(ndim);
	strides_[ndim - 1] = 1;
	for (size_t i = ndim - 1; i > 0; i--) strides_[i - 1] = strides_[i] * shape_[i];
	size_ = strides_[0] * shape_[0];
}

template <typename T>
Tmat<T>::Tmat(const std::vector<size_t>& shape):offset_{ 0 }, data_ptr_{ std::make_shared<std::vector<T>>() } {
	initShape(shape);
	data_ptr_->resize(size_);
}

template <typename T>
Tmat<T>::Tmat(std::initializer_list<size_t> shape) :offset_{ 0 }, data_ptr_{ std::make_shared<std::vector<T>>() } {
	initShape(std::vector<size_t>(shape));
	data_ptr_->resize(size_);
}

template <typename T>
Tmat<T>::Tmat(const std::vector<size_t>& shape, const std::vector<T>& data) {
	initShape(shape);
	check_data_size(size_, data.size(), *this);
	data_ptr_ = std::make_shared<std::vector<T>>(data);
}

template <typename T>
Tmat<T> Tmat<T>:: zeros(const std::vector<size_t>& shape) {
	Tmat<T> res;
	res.initShape(shape);
	res.data_ptr_->assign(res.size_, T(0));
	return res;
}

template <typename T>
Tmat<T> Tmat<T>::ones(const std::vector<size_t>& shape) {
	Tmat<T> res;
	res.initShape(shape);
	res.data_ptr_->assign(res.size_, T(1));
	return res;
}

template <typename T>
const std::vector<size_t>& Tmat<T>::shape() const{
	return shape_;
}

template <typename T>
size_t Tmat<T>::ndim() const{
	return shape_.size();
}

template <typename T>
std::string Tmat<T>::shape_to_str() const {
	if (shape_.empty()) return "[]";
	std::string s = "[";
	for (size_t i = 0; i < shape_.size(); ++i) {
		if (i != 0) s += ", ";
		s += std::to_string(shape_[i]);
	}
	s += "]";
	return s;
}

template <typename T>
template <typename... Args>
T& Tmat<T>::at(Args... args) {
	constexpr size_t n = sizeof...(args);
	check_dim(n, ndim());
	size_t indices[] = { static_cast<size_t>(args)... };
	size_t phys = offset_;
	for (size_t i = 0; i < n; ++i) {
		check_bounds(indices[i], shape_[i], i);
		phys += indices[i] * strides_[i];
	}
	return (*data_ptr_)[phys];
}

template <typename T>
template <typename... Args>
const T& Tmat<T>::at(Args... args) const {
	constexpr size_t n = sizeof...(args);
	check_dim(n, ndim());

	size_t indices[] = { static_cast<size_t>(args)... };
	size_t phys = offset_;
	for (size_t i = 0; i < n; ++i) {
		check_bounds(indices[i], shape_[i], i);
		phys += indices[i] * strides_[i];
	}
	return (*data_ptr_)[phys];
}

int main()
{
	Tmat<int> f({2,3},{1,2,3,4,5,6});
	std::cout << f.at(1,1);
}