#include "lady_obj.h"

#include <cstring>

namespace Lady {
LadyValue::LadyValue(LadyValueType type, bool is_constant, LadyValue *parent) {
  this->parent = parent;
  this->is_constant = is_constant;
  switch (type) {
    case LADY_NUM:
      this->type = "number";
      break;
    case LADY_STRING:
      this->type = "string";
      break;
    default:
      break;
  }
}
LadyValue::LadyValue(const LadyValue &value)
    : data(value.data), data_length(value.data_length), type(value.type) {
  is_copy = true;
}
LadyValue::~LadyValue() {
  if (!is_copy) {
    delete data;
  }
  for (LadyValue *value : children) {
    delete value;
  }
}
double LadyValue::get_num() {
  if (type == "number" && data_length >= 1) {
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
  if (type == "number") {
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

LadyObject::~LadyObject() {
  for (LadyObject *obj : children) {
    delete obj;
  }
}
}  // namespace Lady
