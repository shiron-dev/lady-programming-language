#include "lady_obj.h"

namespace Lady {
LadyValue::LadyValue(LadyValueType type) {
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
LadyValue::~LadyValue() { delete data; }
int LadyValue::get_num() {
  if (type == "number" && data_length >= 1) {
    // TODO(s): 255以上、マイナスに対応
    return static_cast<int>(data[0]);
  } else {
    // TODO(s): エラー
    return -1;
  }
}
void LadyValue::set_num(int num) {
  if (type == "number") {
    if (data_length != 0) {
      delete data;
    }
    data = new std::byte{static_cast<std::byte>(num)};
    data_length = 1;
  } else {
    // TODO(s): エラー
  }
}

LadyObject::~LadyObject() {
  for (LadyObject* obj : children) {
    delete obj;
  }
}
}  // namespace Lady
