#include "lady_obj.h"

#include <cstring>

namespace Lady {
LadyValue::LadyValue(LadyValueType type, bool is_constant) {
  this->is_constant = is_constant;
  this->type = type;
  data_length = 0;
}
LadyValue::LadyValue(const LadyValue &value) {
  this->type = value.type;
  if (value.data_length != 0) {
    switch (this->type) {
      case LADY_NUM:
        this->set_num(value.get_num());
        break;
      case LADY_BOOL:
        this->set_bool(value.get_bool());
        break;
      case LADY_STRING:
        this->set_str(value.get_to_str());

      default:
        break;
    }
  }
  // is_copy = true;
}
LadyValue::~LadyValue() {
  // if (!is_copy) {
  if (data_length != 0) {
    delete data;
  }
  for (auto obj : children) {
    delete obj.second;
  }
}
void LadyValue::delete_data_safe() {
  if (data_length != 0) {
    delete data;
    data_length = 0;
  }
}
void LadyValue::set_type(LadyValueType type) { this->type = type; }
void LadyValue::set_type(std::string type) {
  this->type = LADY_EX;
  this->type_ex = type;
}
LadyValueType LadyValue::get_type() const { return type; }
std::string LadyValue::get_type_ex() const { return type_ex; }
double LadyValue::get_num() const {
  if (type == LADY_NUM && data_length >= 1) {
    union {
      double d;
      std::byte c[8];
    } u_data;
    memcpy(u_data.c, data, sizeof(u_data.c));
    return u_data.d;
  }
  if (type == LADY_BOOL) {
    return get_bool() ? 1 : 0;
  }
  throw;
}
void LadyValue::set_num(double num) {
  if (is_locked) {
    throw;
  }
  if (type == LADY_NUM) {
    delete_data_safe();
    union u_num {
      double d;
      std::byte c[8];
    } u_num = {0};
    u_num.d = num;
    data = new std::byte[sizeof(u_num)];
    memcpy(data, u_num.c, sizeof(u_num));
    data_length = sizeof data;
  } else {
    throw;
  }
  if (is_constant) {
    is_locked = true;
  }
}
void LadyValue::set_str(std::string str) {
  if (type == LADY_STRING) {
    delete_data_safe();
    const char *c = str.c_str();
    data_length = strlen(c);
    data = new std::byte[data_length];
    for (size_t i = 0; i < data_length; i++) {
      data[i] = static_cast<std::byte>(c[i]);
    }
  } else {
    throw;
  }
}
bool LadyValue::get_bool() const {
  if (type == LADY_BOOL && data_length != 0) {
    return data[0] == static_cast<std::byte>(0xff);
  } else {
    throw;
  }
}
void LadyValue::set_bool(bool flag) {
  if (type == LADY_BOOL) {
    delete_data_safe();
    data = new std::byte[1];
    data_length = 1;
    data[0] =
        flag ? static_cast<std::byte>(0xff) : static_cast<std::byte>(0x00);
  } else {
    throw;
  }
}
std::string LadyValue::get_identifier() const { return get_to_str(); }
void LadyValue::set_identifier(std::string identifier) {
  if (type == LADY_STRING) {
    delete_data_safe();
    const char *c = identifier.c_str();
    data_length = strlen(c);
    data = new std::byte[data_length];
    for (size_t i = 0; i < data_length; i++) {
      data[i] = static_cast<std::byte>(c[i]);
    }
  } else {
    throw;
  }
}
std::string LadyValue::get_to_str() const {
  if (type == LADY_STRING || type == LADY_IDENTIFIER) {
    char *c = new char[data_length + 1];
    for (size_t i = 0; i < data_length; i++) {
      c[i] = static_cast<char>(data[i]);
    }
    c[data_length] = '\0';
    return std::string(c);
  }
  if (type == LADY_NUM) {
    std::string str = std::to_string(get_num());
    for (size_t i = str.length() - 1; 0 <= i; i--) {
      if (str[i] == '0') {
        str = str.substr(0, i);
      } else {
        break;
      }
    }
    if (str[str.length() - 1] == '.') {
      str = str.substr(0, str.length() - 1);
    }
    return str;
  }
  if (type == LADY_BOOL) {
    if (get_bool()) {
      return "true";
    } else {
      return "false";
    }
  }
  if (type == LADY_LIST) {
    printf("[");
    bool is_start = true;
    for (auto obj : children) {
      if (!is_start) {
        printf(",");
      }
      is_start = false;
      printf(" %s", obj.second->get_value()->get_to_str().c_str());
    }
    printf("]");
  }
  if (type == LADY_OBJ || type == LADY_EX) {
    printf("{");
    bool is_start = true;
    for (auto obj : children) {
      if (!is_start) {
        printf(",");
      }
      is_start = false;
      printf(" %s:%s", obj.first.c_str(),
             obj.second->get_value()->get_to_str().c_str());
    }
    printf("}");
  }
  return "";
}

LadyObject::LadyObject(LadyObjectType type) {
  this->type = type;
  switch (this->type) {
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
LadyObject::LadyObject(const LadyObject &obj) {
  this->type = obj.type;
  this->name = obj.name;
  if (obj.value != nullptr) {
    this->value = new LadyValue(*obj.value);
  }
  if (obj.func != nullptr) {
    this->func = new LadyFuncObject(*obj.func);
  }
}
LadyObject::~LadyObject() {
  if (value != nullptr) {
    delete value;
  }
  if (func != nullptr) {
    delete func;
  }
}
LadyObjectType LadyObject::get_type() const { return type; }
LadyValue *LadyObject::get_value() const { return value; }
LadyFuncObject *LadyObject::get_func() const { return func; }
void LadyObject::set_func(LadyFuncObject *func) {
  if (type == LADY_FUNC) {
    if (this->func != nullptr) {
      delete this->func;
    }
    this->func = func;
  } else {
    throw;
  }
}

}  // namespace Lady
