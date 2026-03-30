#include "aisf_trace/common/attribute.h"

#include <algorithm>

namespace aisf_trace {
namespace common {

void AttributeValue::Destroy() {
    switch (type_) {
        case AttributeValueType::kString:
            value_.string_val.~basic_string();
            break;
        case AttributeValueType::kBoolArray:
            value_.bool_array.~vector();
            break;
        case AttributeValueType::kIntArray:
            value_.int_array.~vector();
            break;
        case AttributeValueType::kInt64Array:
            value_.int64_array.~vector();
            break;
        case AttributeValueType::kUIntArray:
            value_.uint_array.~vector();
            break;
        case AttributeValueType::kUInt64Array:
            value_.uint64_array.~vector();
            break;
        case AttributeValueType::kDoubleArray:
            value_.double_array.~vector();
            break;
        case AttributeValueType::kStringArray:
            value_.string_array.~vector();
            break;
        default:
            break;
    }
}

void AttributeValue::CopyFrom(const AttributeValue& other) {
    switch (type_) {
        case AttributeValueType::kBool:
            value_.bool_val = other.value_.bool_val;
            break;
        case AttributeValueType::kInt:
            value_.int_val = other.value_.int_val;
            break;
        case AttributeValueType::kInt64:
            value_.int64_val = other.value_.int64_val;
            break;
        case AttributeValueType::kUInt:
            value_.uint_val = other.value_.uint_val;
            break;
        case AttributeValueType::kUInt64:
            value_.uint64_val = other.value_.uint64_val;
            break;
        case AttributeValueType::kDouble:
            value_.double_val = other.value_.double_val;
            break;
        case AttributeValueType::kString:
            new (&value_.string_val) std::string(other.value_.string_val);
            break;
        case AttributeValueType::kBoolArray:
            new (&value_.bool_array) std::vector<bool>(other.value_.bool_array);
            break;
        case AttributeValueType::kIntArray:
            new (&value_.int_array) std::vector<int>(other.value_.int_array);
            break;
        case AttributeValueType::kInt64Array:
            new (&value_.int64_array) std::vector<int64_t>(other.value_.int64_array);
            break;
        case AttributeValueType::kUIntArray:
            new (&value_.uint_array) std::vector<unsigned int>(other.value_.uint_array);
            break;
        case AttributeValueType::kUInt64Array:
            new (&value_.uint64_array) std::vector<uint64_t>(other.value_.uint64_array);
            break;
        case AttributeValueType::kDoubleArray:
            new (&value_.double_array) std::vector<double>(other.value_.double_array);
            break;
        case AttributeValueType::kStringArray:
            new (&value_.string_array) std::vector<std::string>(other.value_.string_array);
            break;
        default:
            break;
    }
}

void AttributeValue::MoveFrom(AttributeValue&& other) {
    switch (type_) {
        case AttributeValueType::kBool:
            value_.bool_val = other.value_.bool_val;
            break;
        case AttributeValueType::kInt:
            value_.int_val = other.value_.int_val;
            break;
        case AttributeValueType::kInt64:
            value_.int64_val = other.value_.int64_val;
            break;
        case AttributeValueType::kUInt:
            value_.uint_val = other.value_.uint_val;
            break;
        case AttributeValueType::kUInt64:
            value_.uint64_val = other.value_.uint64_val;
            break;
        case AttributeValueType::kDouble:
            value_.double_val = other.value_.double_val;
            break;
        case AttributeValueType::kString:
            new (&value_.string_val) std::string(std::move(other.value_.string_val));
            break;
        case AttributeValueType::kBoolArray:
            new (&value_.bool_array) std::vector<bool>(std::move(other.value_.bool_array));
            break;
        case AttributeValueType::kIntArray:
            new (&value_.int_array) std::vector<int>(std::move(other.value_.int_array));
            break;
        case AttributeValueType::kInt64Array:
            new (&value_.int64_array) std::vector<int64_t>(std::move(other.value_.int64_array));
            break;
        case AttributeValueType::kUIntArray:
            new (&value_.uint_array) std::vector<unsigned int>(std::move(other.value_.uint_array));
            break;
        case AttributeValueType::kUInt64Array:
            new (&value_.uint64_array) std::vector<uint64_t>(std::move(other.value_.uint64_array));
            break;
        case AttributeValueType::kDoubleArray:
            new (&value_.double_array) std::vector<double>(std::move(other.value_.double_array));
            break;
        case AttributeValueType::kStringArray:
            new (&value_.string_array) std::vector<std::string>(std::move(other.value_.string_array));
            break;
        default:
            break;
    }
}

bool AttributeValue::operator==(const AttributeValue& other) const {
    if (type_ != other.type_) {
        return false;
    }

    switch (type_) {
        case AttributeValueType::kNull:
            return true;
        case AttributeValueType::kBool:
            return value_.bool_val == other.value_.bool_val;
        case AttributeValueType::kInt:
            return value_.int_val == other.value_.int_val;
        case AttributeValueType::kInt64:
            return value_.int64_val == other.value_.int64_val;
        case AttributeValueType::kUInt:
            return value_.uint_val == other.value_.uint_val;
        case AttributeValueType::kUInt64:
            return value_.uint64_val == other.value_.uint64_val;
        case AttributeValueType::kDouble:
            return value_.double_val == other.value_.double_val;
        case AttributeValueType::kString:
            return value_.string_val == other.value_.string_val;
        case AttributeValueType::kBoolArray:
            return value_.bool_array == other.value_.bool_array;
        case AttributeValueType::kIntArray:
            return value_.int_array == other.value_.int_array;
        case AttributeValueType::kInt64Array:
            return value_.int64_array == other.value_.int64_array;
        case AttributeValueType::kUIntArray:
            return value_.uint_array == other.value_.uint_array;
        case AttributeValueType::kUInt64Array:
            return value_.uint64_array == other.value_.uint64_array;
        case AttributeValueType::kDoubleArray:
            return value_.double_array == other.value_.double_array;
        case AttributeValueType::kStringArray:
            return value_.string_array == other.value_.string_array;
        default:
            return false;
    }
}

}  // namespace common
}  // namespace aisf_trace