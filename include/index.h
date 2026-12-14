#pragma once

#include <functional>
#include <memory>

template <typename T>
class Vector;

template <typename T>
class VectorMetadata {
    /** The metric space of the vector */
    static std::function<double(Vector<T>, Vector<T>)> metric;
};

template <typename T>
class Vector {
    std::shared_ptr<VectorMetadata<T>> metadata;
};
