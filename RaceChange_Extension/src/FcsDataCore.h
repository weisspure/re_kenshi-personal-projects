#pragma once

#include <map>
#include <string>
#include <vector>

/**
 * @brief Runtime-free copy of the FCS data we need from one object reference.
 *
 * Kenshi stores dialogue action references in `GameDataReference`. That type is owned by
 * the game/runtime libraries, which makes it awkward and unsafe to construct in unit tests.
 * This small struct keeps only the fields that RaceChange decision code reads:
 * the referenced object's string id, the three numeric `value[]` slots, and a pre-rendered
 * pointer description for diagnostics.
 */
struct FcsReferenceInfo
{
	/** Referenced FCS object id, such as a target `RACE` record sid. */
	std::string sid;

	/** FCS reference value slots. RaceChange currently treats `values[0]` as intent. */
	int values[3];

	/** Human-readable description of the resolved runtime pointer, used only in diagnostics. */
	std::string pointerDescription;
};

/** Collection of references under one FCS objectReferences key, such as "change race". */
typedef std::vector<FcsReferenceInfo> FcsReferenceList;

/** Runtime-free mirror of `GameData::objectReferences` for pure unit tests. */
typedef std::map<std::string, FcsReferenceList> FcsReferenceMap;

/** Runtime-free mirror of `GameData::sdata` for pure unit tests. */
typedef std::map<std::string, std::string> FcsStringMap;

/**
 * @brief Find a mutable reference list for a field key.
 *
 * @return Pointer to the list when the key exists and has at least one reference;
 * otherwise `0`. Empty lists are treated as absent because callers need a usable first
 * reference, not just a present key.
 */
FcsReferenceList* FindFcsReferenceList(FcsReferenceMap* references, const std::string& key);

/**
 * @brief Read a string field from a pure FCS string map.
 *
 * @return The stored value, or an empty string when the map pointer is null or the key is
 * missing. This matches the forgiving behavior expected from optional FCS fields.
 */
std::string GetFcsStringFieldValue(const FcsStringMap* fields, const std::string& key);

/**
 * @brief Build a compact diagnostic summary of all object reference keys.
 *
 * The summary is used when debugging authored dialogue actions. It reports each key,
 * list count, and first reference preview without requiring real Kenshi `GameData`.
 */
std::string DescribeFcsReferenceKeys(const FcsReferenceMap* references);

/**
 * @brief Describe the first reference under a single key.
 *
 * @return `data=null`, `missing`, `empty`, or a stable string containing sid, values, and
 * pointer text. Tests pin these strings because they document hostile-input behavior.
 */
std::string DescribeFirstFcsReferenceValue(const FcsReferenceMap* references, const std::string& key);
