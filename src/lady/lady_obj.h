#ifndef SRC_LADY_LADY_OBJ_H_
#define SRC_LADY_LADY_OBJ_H_

#include <string>
#include <utility>
#include <vector>

#include "func.h"

namespace Lady {
enum LadyValueType {
  LADY_NUM,
  LADY_STRING,
  LADY_BOOL,
  LADY_IDENTIFIER,
  LADY_EX,
  LADY_OBJ,
  LADY_LIST,
  LADY_ANY_TYPE
};
class LadyValue {
 private:
  std::byte* data;
  size_t data_length = 0;
  LadyValueType type = LADY_ANY_TYPE;
  std::string type_ex = "";
  // bool is_copy = false;
  bool is_constant = false;
  bool is_locked = false;
  void delete_data_safe();

 public:
  explicit LadyValue(LadyValueType type = LADY_ANY_TYPE,
                     bool is_constant = false);
  LadyValue(const LadyValue& value);
  ~LadyValue();
  void set_type(LadyValueType type);
  void set_type(std::string type);
  LadyValueType get_type() const;
  std::string get_type_ex() const;
  double get_num() const;
  void set_num(double num);
  std::string get_to_str() const;
  void set_str(std::string str);
  bool get_bool() const;
  void set_bool(bool flag);
  std::string get_identifier() const;
  void set_identifier(std::string identifier);
  std::vector<std::pair<std::string, LadyObject*>> children;
};

enum LadyObjectType { LADY_VALUE, LADY_LITERAL, LADY_FUNC, LADY_NONE };
class LadyObject {
 private:
  LadyObjectType type;
  std::string name;
  LadyValue* value = nullptr;
  LadyFuncObject* func = nullptr;

 public:
  explicit LadyObject(LadyObjectType type);
  LadyObject(const LadyObject& obj);
  ~LadyObject();
  LadyObjectType get_type() const;
  LadyValue* get_value() const;
  LadyFuncObject* get_func() const;
  void set_func(LadyFuncObject* func);
};
}  // namespace Lady

#endif  // SRC_LADY_LADY_OBJ_H_
