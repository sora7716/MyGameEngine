#include "DefenseObjectData.h"

//データの取得
const std::vector<GameObject*>& DefenseObjectData::GetDataByType(DefenseObjectType type) const {
    return data[static_cast<uint32_t>(type)];
}

//データの取得
const std::vector<GameObject*>& DefenseObjectData::GetDataByIndex(uint32_t index) const {
    return data[index];
}
