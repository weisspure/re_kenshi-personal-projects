#include "FcsDataCore.h"

#include <sstream>

namespace
{
std::string IntToStringCore(int value)
{
	std::ostringstream stream;
	stream << value;
	return stream.str();
}
}

FcsReferenceList* FindFcsReferenceList(FcsReferenceMap* references, const std::string& key)
{
	if (references == 0)
		return 0;

	FcsReferenceMap::iterator it = references->find(key);
	if (it == references->end())
		return 0;

	if (it->second.empty())
		return 0;

	return &it->second;
}

std::string GetFcsStringFieldValue(const FcsStringMap* fields, const std::string& key)
{
	if (fields == 0)
		return "";

	FcsStringMap::const_iterator it = fields->find(key);
	if (it == fields->end())
		return "";

	return it->second;
}

std::string DescribeFcsReferenceKeys(const FcsReferenceMap* references)
{
	if (references == 0)
		return "lineData=null";

	if (references->empty())
		return "none";

	std::string result;
	for (FcsReferenceMap::const_iterator it = references->begin(); it != references->end(); ++it)
	{
		if (!result.empty())
			result += "; ";

		result += it->first + "[" + IntToStringCore((int)it->second.size()) + "]";

		if (!it->second.empty())
		{
			const FcsReferenceInfo& first = it->second[0];
			result += " firstSid=\"" + first.sid + "\"";
			result += " firstVal0=" + IntToStringCore(first.values[0]);
			result += " firstPtr={" + first.pointerDescription + "}";
		}
	}

	return result;
}

std::string DescribeFirstFcsReferenceValue(const FcsReferenceMap* references, const std::string& key)
{
	if (references == 0)
		return "data=null";

	FcsReferenceMap::const_iterator it = references->find(key);
	if (it == references->end())
		return "missing";

	if (it->second.empty())
		return "empty";

	const FcsReferenceInfo& first = it->second[0];
	return "sid=\"" + first.sid + "\"" +
		   " | values=(" + IntToStringCore(first.values[0]) + "," + IntToStringCore(first.values[1]) + "," + IntToStringCore(first.values[2]) + ")" +
		   " | ptr={" + first.pointerDescription + "}";
}
