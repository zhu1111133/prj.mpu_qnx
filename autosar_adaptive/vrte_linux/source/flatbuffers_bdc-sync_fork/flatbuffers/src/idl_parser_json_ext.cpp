/// @copyright 2022 Robert Bosch GmbH. All rights reserved.
//
/// @file      idl_parser_json_ext.cpp
/// @brief     JSON parser extensions on top of FB
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================

#include "flatbuffers/idl.h"

namespace flatbuffers {

bool JsonPathParser::ParsePath(const std::string &path, const Value *&value,
                               std::string &error) {
  value_ = value;
  cursor_ = &path.front();

  if ((cursor_[0] != '$') || (cursor_[1] != '.')) {
    error_ = "expected '$.' at beginning of path";
    error = error_;
    return false;
  }
  cursor_++;
  state_ = ParserState::PARSE_STRUCT;
  const char *terminator = &path.back() + 1;

  do {
    // Parse the next part of the path
    if (state_ == ParserState::PARSE_STRUCT) {
      if (value_->type.base_type != BASE_TYPE_STRUCT) {
        error_ = "'" + value_->key + "' is not a table type";
        error = error_;
        return false;
      }
      if (!ParseStruct()) {
        error = error_;
        return false;
      }
      // ParserState::PARSE_VECTOR
    } else {
      if (value_->type.base_type != BASE_TYPE_VECTOR) {
        error_ = "'" + value_->key + "' is not a vector type";
        error = error_;
        return false;
      }
      if (cursor_[1U] == '?') {
        if (!ParseArrayFilter()) {
          error = error_;
          return false;
        }
      } else {
        if (!ParseArrayIndex()) {
          error = error_;
          return false;
        }
      }
    }

    // Check what comes next
    if (*cursor_ == '.') {
      state_ = ParserState::PARSE_STRUCT;
    } else if (*cursor_ == '[') {
      state_ = ParserState::PARSE_VECTOR;
    } else if (cursor_ != terminator) {
      error_ = "unexpected token: ";
      error_ += *cursor_;
      error = error_;
      return false;
    }
  } while (cursor_ != terminator);

  value = value_;
  return true;
}

bool JsonPathParser::ParseStruct() {
  static const std::regex re{ "\\.(\\w+)" };

  bool success = std::regex_search(cursor_, match_, re);
  if (!success) {
    error_ = "syntax error in path (key)";
    return false;
  }

  auto key = match_.str(1);
  cursor_ += match_.str(0).length();

  for (auto &child : value_->children) {
    if (child.key == key) {
      value_ = &child;
      return true;
    }
  }

  error_ = "key not found: " + key;
  return false;
}

bool JsonPathParser::ParseArrayFilter() {
  static const std::regex re{ "\\[\\?\\(\\@\\.(\\w+)=='?(\\w+)'?\\)\\]" };

  bool success = std::regex_search(cursor_, match_, re);
  if (!success) {
    error_ = "syntax error in path (array filter)";
    return false;
  }

  auto key = match_.str(1);
  auto value = match_.str(2);
  cursor_ += match_.str(0).length();

  bool found = false;
  for (auto &child : value_->children) {
    for (auto &child_inner : child.children) {
      if (child_inner.key == key && child_inner.content == value) {
        if (!found) {
          value_ = &child;
          found = true;
        } else {
          error_ = "filter is ambiguous: " + key + "==" + value;
          return false;
        }
      }
    }
  }
  if (found) { return true; }

  error_ = "no match for filter: " + key + "==" + value;
  return false;
}

bool JsonPathParser::ParseArrayIndex() {
  static const std::regex re{ "\\[(\\d+)\\]" };

  bool success = std::regex_search(cursor_, match_, re);
  if (!success) {
    error_ = "syntax error in path (array index)";
    return false;
  }

  auto idx = stoi(match_.str(1));
  cursor_ += match_.str(0).length();

  if ((idx < 0) || (static_cast<size_t>(idx) >= value_->children.size())) {
    error_ = "array index out of bounds";
    return false;
  }

  value_ = &value_->children[idx];
  return true;
}

void JsonTree::StartTree(StructDef *root_struct_def_,
                         SymbolTable<Type> &types) {
  IncreaseDepth();
  for (auto &type : types.vec) {
    if (type->struct_def == root_struct_def_) {
      root_.type = *type;
      return;
    }
  }
  // This should never happen
  assert(false);
}

void JsonTree::PushValue(Value &value) {
  value_stack_.back().emplace_back(value);
  if (value.is_path) { path_values_.emplace_back(value); }
}

void JsonTree::InsertValue(Value &value) {
  value_stack_.back().insert(value_stack_.back().begin(), value);
  if (value.is_path) { path_values_.emplace_back(value); }
}

void JsonTree::SetObjectMembers(Value &value) {
  // Consume the deepest depth
  value.children = std::move(value_stack_.back());
  value_stack_.pop_back();
}

void JsonTree::IncreaseDepth() {
  value_stack_.push_back({});
}

void JsonTree::EndTree() {
  assert(value_stack_.size() == 1);
  root_.children = std::move(value_stack_.front());
  value_stack_.pop_back();
}

FLATBUFFERS_CHECKED_ERROR JsonTree::ResolvePaths(
    FlatBufferBuilder &builder, const std::string &file_being_parsed,
    std::string &error) {
  JsonPathParser parser;
  for (auto &path_value : path_values_) {
    // Get the target value
    const Value *target_value = &root_;
    auto &path = path_value.content;
    if (!parser.ParsePath(path, target_value, error)) {
      Message(path_value, file_being_parsed, error);
      return CheckedError(true);
    }

    // Check whether the value is of the type we expected
    if (path_value.type.struct_def != target_value->type.struct_def) {
      error = "wrong type ref (expected '" + path_value.type.struct_def->name +
              "', got '" + target_value->type.struct_def->name + "')";
      Message(path_value, file_being_parsed, error);
      return CheckedError(true);
    }

    uoffset_t target =
        static_cast<uoffset_t>(StringToUInt(target_value->constant.c_str()));
    // From here on the actual offset can be negative in case of forward
    // references. We allow this by casting to soffset_t and changing
    // flatbuffer's GetPointer() function to treat the offset as signed.
    // TODO:
    // For a super clean solution, the template struct Offset<T> and
    // possibly other locations need to be changed to use soffset_t.
    soffset_t diff = static_cast<soffset_t>(path_value.offset_in_fb) -
                     static_cast<soffset_t>(target);
    builder.WriteScalarAtOffset<soffset_t>(path_value.offset_in_fb, diff);
  }
  return CheckedError(false);
}

void JsonTree::Message(const Value &value, const std::string &file_being_parsed,
                       std::string &msg) {
  std::string file_loc;
  file_loc += file_being_parsed.length() ? AbsolutePath(file_being_parsed) : "";
  // clang-format off

  #ifdef _WIN32  // MSVC alike
    file_loc +=
        "(" + NumToString(value.line) + ", " + NumToString(value.col) + ")";
  #else  // gcc alike
    if (file_being_parsed.length()) file_loc += ":";
    file_loc += NumToString(value.line) + ": " + NumToString(value.col);
  #endif
  // clang-format on
  msg = file_loc + ": " + msg;
}

}  // namespace flatbuffers