#include "lady_obj.h"

#include <cstring>

namespace Lady {
LadyValue::LadyValue(LadyValueType type, bool is_constant) {
  this->is_constant = is_constant;
  this->type = type;
}
LadyValue::LadyValue(const LadyValue &value)
    : data(value.data), data_length(value.data_length), type(value.type) {
  is_copy = true;
}
LadyValue::~LadyValue() {
  if (!is_copy) {
    delete data;
  }
}
void LadyValue::set_type(LadyValueType type) { this->type = type; }
LadyValueType LadyValue::get_type() { return type; }
double LadyValue::get_num() {
  if (type == LADY_NUM && data_length >= 1) {
    // TODO(s): 255以上、マイナスに対応
    union {
      double d;
      std::byte c[8];
    } u_data;
    memcpy(u_data.c, data, sizeof(u_data.c));
    return u_data.d;
  } else {
    // TODO(s): エラ
    return -1;
  }
}
void LadyValue::set_num(double num) {
  if (is_locked) {
    // TODO(s): エラー
    return;
  }
  if (type == LADY_NUM) {
    if (data_length != 0) {
      delete data;
      data_length = 0;
    }
    union u_num {
      double d;
      std::byte c[8];
    } u_num = {0};
    u_num.d = num;
    data = new std::byte[sizeof(u_num)];
    memcpy(data, u_num.c, sizeof(u_num));
    data_length = sizeof data;
  } else {
    // TODO(s): エラー
    return;
  }
  if (is_constant) {
    is_locked = true;
  }
}

LadyObject::LadyObject(LadyObjectType type) : type(type) {
  switch (type) {
    case LADY_VALUE:
      value = new LadyValue();
      break;
    case LADY_FUNC:
      func = new LadyFuncObject();
      break;
    case LADY_NONE:
      // 何もさせない
      break;
    default:
      break;
  }
}
LadyObject::~LadyObject() {
  if (value != nullptr) {
    delete value;
  }
  if (func != nullptr) {
    delete func;
  }
  for (LadyObject *obj : children) {
    delete obj;
  }
}
LadyObjectType LadyObject::get_type() { return type; }
LadyObject *LadyObject::get_parent() { return parent; }
LadyValue *LadyObject::get_value() { return value; }
LadyFuncObject *LadyObject::get_func() { return func; }

}  // namespace Lady
