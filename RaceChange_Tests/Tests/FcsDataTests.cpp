#include "RaceChangeTest.h"

#include "FcsDataCore.h"

namespace
{
FcsReferenceInfo MakeReference(const std::string& sid, int value0, int value1, int value2, const std::string& pointerDescription)
{
	FcsReferenceInfo ref;
	ref.sid = sid;
	ref.values[0] = value0;
	ref.values[1] = value1;
	ref.values[2] = value2;
	ref.pointerDescription = pointerDescription;
	return ref;
}
}

TEST_CASE("FindFcsReferenceList", "[FcsData]")
{
	SECTION("null maps return null")
	{
		CHECK(FindFcsReferenceList(0, "change race") == 0);
	}

	SECTION("missing reference keys return null")
	{
		FcsReferenceMap references;

		CHECK(FindFcsReferenceList(&references, "change race") == 0);
	}

	SECTION("empty reference lists return null")
	{
		FcsReferenceMap references;
		references["change race"] = FcsReferenceList();

		CHECK(FindFcsReferenceList(&references, "change race") == 0);
	}

	SECTION("populated reference lists return a mutable list")
	{
		FcsReferenceMap references;
		references["change race"].push_back(MakeReference("race_greenlander", 1, 2, 3, "null"));

		FcsReferenceList* refs = FindFcsReferenceList(&references, "change race");

		REQUIRE(refs != 0);
		CHECK((*refs)[0].sid == "race_greenlander");
		(*refs)[0].sid = "race_scorchlander";
		CHECK(references["change race"][0].sid == "race_scorchlander");
	}
}

TEST_CASE("GetFcsStringFieldValue", "[FcsData]")
{
	SECTION("null maps return an empty string")
	{
		CHECK(GetFcsStringFieldValue(0, "text0") == "");
	}

	SECTION("missing string keys return an empty string")
	{
		FcsStringMap fields;

		CHECK(GetFcsStringFieldValue(&fields, "text0") == "");
	}

	SECTION("existing string keys return their value")
	{
		FcsStringMap fields;
		fields["text0"] = "hello";

		CHECK(GetFcsStringFieldValue(&fields, "text0") == "hello");
	}
}

TEST_CASE("DescribeFcsReferenceKeys", "[FcsData]")
{
	SECTION("null maps report lineData=null")
	{
		CHECK(DescribeFcsReferenceKeys(0) == "lineData=null");
	}

	SECTION("records without reference keys report none")
	{
		FcsReferenceMap references;

		CHECK(DescribeFcsReferenceKeys(&references) == "none");
	}

	SECTION("empty reference lists report the key and zero count")
	{
		FcsReferenceMap references;
		references["change race"] = FcsReferenceList();

		CHECK(DescribeFcsReferenceKeys(&references) == "change race[0]");
	}

	SECTION("populated reference lists include key, count, first value, and pointer text")
	{
		FcsReferenceMap references;
		references["change race"].push_back(MakeReference("race_greenlander", 1, 2, 3, "null"));

		std::string description = DescribeFcsReferenceKeys(&references);

		CHECK(description.find("change race[1]") != std::string::npos);
		CHECK(description.find("firstSid=\"race_greenlander\"") != std::string::npos);
		CHECK(description.find("firstVal0=1") != std::string::npos);
		CHECK(description.find("firstPtr={null}") != std::string::npos);
	}
}

TEST_CASE("DescribeFirstFcsReferenceValue", "[FcsData]")
{
	SECTION("null maps report data=null")
	{
		CHECK(DescribeFirstFcsReferenceValue(0, "race") == "data=null");
	}

	SECTION("missing reference keys report missing")
	{
		FcsReferenceMap references;

		CHECK(DescribeFirstFcsReferenceValue(&references, "race") == "missing");
	}

	SECTION("empty reference lists report empty")
	{
		FcsReferenceMap references;
		references["race"] = FcsReferenceList();

		CHECK(DescribeFirstFcsReferenceValue(&references, "race") == "empty");
	}

	SECTION("populated references report sid, values, and pointer text")
	{
		FcsReferenceMap references;
		references["race"].push_back(MakeReference("race_greenlander", 1, 2, 3, "null"));

		CHECK(DescribeFirstFcsReferenceValue(&references, "race") == "sid=\"race_greenlander\" | values=(1,2,3) | ptr={null}");
	}
}
