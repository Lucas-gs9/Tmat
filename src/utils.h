#pragma once
#include<iostream>
#include<string>
#include<vector>
#include "Tmat.h"

inline void panic(const std::string& msg) {
	std::cerr << "[Tmat Error] " << msg << std::endl;
	std::exit(1);
}

inline void check_dim(size_t actual, size_t expected) {
    if (actual != expected) {
        panic("Dimension mismatch: expected " + std::to_string(expected) +
            "D, got " + std::to_string(actual) + "D");
    }
}

inline void check_bounds(size_t idx, size_t size, size_t dim) {
    if (idx >= size) {
        panic("Index " + std::to_string(idx) +
            " out of bounds [0, " + std::to_string(size) +
            ") at dimension " + std::to_string(dim));
    }
}

template<typename T>
inline void check_shape_match(const Tmat<T>& a,
    const Tmat<T>& b,
    const std::string& op) {
    if (a != b) {
        panic("Shape mismatch in " + op + ": " +
            a.shape_to_str() + " vs " + b.shape_to_str());
    }
}

template<typename T>
inline void check_data_size(size_t expected_size,
    size_t actual_size,
    const Tmat<T>& a) {
    if (expected_size != actual_size) {
        panic("Data size mismatch: shape " + a.shape_to_str() +
            " requires " + std::to_string(expected_size) +
            " elements, but got " + std::to_string(actual_size));
    }
}