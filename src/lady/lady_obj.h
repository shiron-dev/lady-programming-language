#ifndef SRC_LADY_LADY_OBJ_H_
#define SRC_LADY_LADY_OBJ_H_

#include <string>
#include <vector>

namespace Lady {
enum LadyValueType { LADY_NUM, LADY_STRING, LADY_ANY_TYPE };
class LadyValue {
 private:
  std::byte* data;
  size_t data_length = 0;
  LadyValueType type = LADY_ANY_TYPE;
  std::string type_ex = "";
  LadyValue* parent = nullptr;
  std::vector<LadyValue*> children;
  bool is_copy = false;
  bool is_constant = false;
  bool is_locked = false;

 public:
  LadyValue(LadyValueType type = LADY_ANY_TYPE, bool is_constant = false,
            LadyValue* parent = nullptr);
  LadyValue(const LadyValue& value);
  ~LadyValue();
  LadyValueType get_type();
  std::string get_ex_type();
  double get_num();
  void set_num(double num);
};
struct LadyObject {
  std::string type;
  std::string name;
  LadyValue* value = nullptr;
  // LadyObject* parent = nullptr;
  // std::vector<LadyObject*> children;
  ~LadyObject();
};
}  // namespace Lady

#endif  // SRC_LADY_LADY_OBJ_H_
