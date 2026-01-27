
#ifndef _EXTENSIONS_H_
#define _EXTENSIONS_H_

/* @brief macro to be inserted into the class that behaves like a wire */
#define WIRE_EXTENSIONS_DECL() \
    vector append(const vector& v) const; \
    vector append(const wire& w) const; \
    vector prepend(const vector& v) const; \
    vector prepend(const wire& w) const; \
    vector extend(uint32_t n) const; \
    vector signextend(uint32_t n) const; \
    void exportas(const std::string& name);

/* @brief macro to be inserted into the class that behaves like a vector */
#define VECTOR_EXTENSIONS_DECL() \
    WIRE_EXTENSIONS_DECL() \
    vector sub(uint32_t offset, uint32_t len) const;

/* @brief macro to be inserted behind the class definition for classes that have the WIRE_EXTENSIONS_DECL() included.
 * @param TYPE the fully qualified name of the class
 */
#define WIRE_EXTENSIONS_IMPL(TYPE) \
    inline sim::vector TYPE::append(const sim::vector& v) const { return sim::append(v, *this); } \
    inline sim::vector TYPE::append(const sim::wire& w) const { return sim::append(w, *this); } \
    inline sim::vector TYPE::prepend(const sim::vector& v) const { return sim::append(*this, v); } \
    inline sim::vector TYPE::prepend(const sim::wire& w) const { return sim::append(*this, w); } \
    inline sim::vector TYPE::extend(uint32_t n) const { return sim::extend(*this, n); } \
    inline sim::vector TYPE::signextend(uint32_t n) const { return sim::signextend(*this, n); } \
    inline void TYPE::exportas(const std::string& name) { return sim::exportas(*this, name); }

 /* @brief macro to be inserted behind the class definition for classes that have the VECTOR_EXTENSIONS_DECL() included.
  * @param TYPE the fully qualified name of the class
  */
#define VECTOR_EXTENSIONS_IMPL(TYPE) \
    WIRE_EXTENSIONS_IMPL(TYPE) \
    inline sim::vector TYPE::sub(uint32_t offset, uint32_t len) const { return sim::sub(*this, offset, len); }

#endif
