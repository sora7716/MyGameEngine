#include "DefenseObjectData.h"

//データの取得
const std::vector<GameObject*>& DefenseObjectData::GetDataByType(DefenseObjectType type) const {
    return data[static_cast<uint32_t>(type)];
}
