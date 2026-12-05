#pragma once
// pybind11 conversion between glm vectors and Python tuples. A pybind11 type
// caster is a template, so unlike the rest of the code it is defined in the
// header.
#include <glm/glm.hpp>
#include <pybind11/pybind11.h>

namespace pybind11::detail {

// glm::vec <-> tuple. Any sequence of numbers of the right length is accepted
// from Python, a tuple is returned.
template <glm::length_t L, typename T, glm::qualifier Q>
struct type_caster<glm::vec<L, T, Q>> {
    using Vec = glm::vec<L, T, Q>;
    PYBIND11_TYPE_CASTER(Vec, const_name("tuple"));

    bool load(handle src, bool convert) {
        if (!isinstance<sequence>(src) || isinstance<str>(src)) {
            return false;
        }
        const auto seq = reinterpret_borrow<sequence>(src);
        if (seq.size() != static_cast<size_t>(L)) {
            return false;
        }
        for (glm::length_t i = 0; i < L; i++) {
            make_caster<T> component;
            if (!component.load(seq[i], convert)) {
                return false;
            }
            value[i] = cast_op<T>(component);
        }
        return true;
    }

    static handle cast(const Vec &vec, return_value_policy, handle) {
        tuple result(L);
        for (glm::length_t i = 0; i < L; i++) {
            result[i] = pybind11::cast(vec[i]);
        }
        return result.release();
    }
};

}  // namespace pybind11::detail
