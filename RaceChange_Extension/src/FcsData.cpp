#include "FcsData.h"

#include "FcsDataCore.h"
#include "Logging.h"

namespace
{
/** Convert a real Kenshi reference into the pure shape used by FcsDataCore. */
FcsReferenceInfo ToFcsReferenceInfo(const GameDataReference& reference)
{
	FcsReferenceInfo info;
	info.sid = reference.sid;
	info.values[0] = reference.values[0];
	info.values[1] = reference.values[1];
	info.values[2] = reference.values[2];
	info.pointerDescription = DescribeGameData(reference.ptr);
	return info;
}

/**
 * Copy only the `GameData::objectReferences` fields that diagnostic helpers need.
 *
 * This keeps unit-testable behavior in `FcsDataCore` while this file remains the thin
 * adapter that knows about Kenshi runtime types.
 */
FcsReferenceMap ToFcsReferenceMap(const GameData* data)
{
	FcsReferenceMap result;
	if (data == 0)
		return result;

	for (auto it = data->objectReferences.begin(); it != data->objectReferences.end(); ++it)
	{
		FcsReferenceList& list = result[it->first];
		for (auto refIt = it->second.begin(); refIt != it->second.end(); ++refIt)
			list.push_back(ToFcsReferenceInfo(*refIt));
	}

	return result;
}
}

Ogre::vector<GameDataReference>::type* FindReferences(GameData* data, const std::string& key)
{
	if (data == 0)
		return 0;

	auto it = data->objectReferences.find(key);
	if (it == data->objectReferences.end() || it->second.empty())
		return 0;

	return &it->second;
}

std::string GetFcsStringField(GameData* data, const std::string& key)
{
	if (data == 0)
		return "";

	auto it = data->sdata.find(key);
	if (it == data->sdata.end())
		return "";

	return it->second;
}

std::string DescribeFcsObjectReferenceKeys(GameData* data)
{
	if (data == 0)
		return DescribeFcsReferenceKeys(0);

	FcsReferenceMap references = ToFcsReferenceMap(data);
	return DescribeFcsReferenceKeys(&references);
}

std::string DescribeFirstFcsReference(GameData* data, const std::string& key)
{
	if (data == 0)
		return DescribeFirstFcsReferenceValue(0, key);

	FcsReferenceMap references = ToFcsReferenceMap(data);
	return DescribeFirstFcsReferenceValue(&references, key);
}

