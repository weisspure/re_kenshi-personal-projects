#include "RaceChangeTest.h"

#include "ActionCore.h"

TEST_CASE("GetRaceChangeActionRole", "[ActionCore]")
{
	SECTION("change race targets the resolved dialogue speaker")
	{
		CHECK(GetRaceChangeActionRole(ACTION_CHANGE_RACE) == RACE_CHANGE_ROLE_SPEAKER);
	}

	SECTION("change other race targets the other main dialogue side")
	{
		CHECK(GetRaceChangeActionRole(ACTION_CHANGE_OTHER_RACE) == RACE_CHANGE_ROLE_OTHER);
	}

	SECTION("unknown action keys fail closed")
	{
		CHECK(GetRaceChangeActionRole("not a race change action") == RACE_CHANGE_ROLE_UNKNOWN);
	}
}

TEST_CASE("IsRaceChangeActionKey", "[ActionCore]")
{
	SECTION("public RaceChange action keys are recognized")
	{
		CHECK(IsRaceChangeActionKey(ACTION_CHANGE_RACE));
		CHECK(IsRaceChangeActionKey(ACTION_CHANGE_OTHER_RACE));
	}

	SECTION("unknown keys are rejected")
	{
		CHECK_FALSE(IsRaceChangeActionKey("not a race change action"));
	}
}

TEST_CASE("CanApplyRaceChangeAction", "[ActionCore]")
{
	SECTION("valid character, race reference, and referenced type are allowed")
	{
		CHECK(CanApplyRaceChangeAction(true, true, true));
	}

	SECTION("missing character is rejected")
	{
		CHECK_FALSE(CanApplyRaceChangeAction(false, true, true));
	}

	SECTION("missing target race is rejected")
	{
		CHECK_FALSE(CanApplyRaceChangeAction(true, false, true));
	}

	SECTION("wrong referenced record type is rejected")
	{
		CHECK_FALSE(CanApplyRaceChangeAction(true, true, false));
	}
}

TEST_CASE("GetRaceChangeIntent", "[ActionCore]")
{
	SECTION("value 0 selects humanoid/default intent")
	{
		CHECK(GetRaceChangeIntent(0) == RACE_CHANGE_INTENT_HUMANOID);
	}

	SECTION("value 1 selects animal intent")
	{
		CHECK(GetRaceChangeIntent(1) == RACE_CHANGE_INTENT_ANIMAL);
	}

	SECTION("negative values are unsupported")
	{
		CHECK(GetRaceChangeIntent(-1) == RACE_CHANGE_INTENT_UNSUPPORTED);
	}

	SECTION("unknown positive values are unsupported")
	{
		CHECK(GetRaceChangeIntent(2) == RACE_CHANGE_INTENT_UNSUPPORTED);
	}
}

TEST_CASE("RaceChangeIntentToString", "[ActionCore]")
{
	SECTION("humanoid intent has stable diagnostic text")
	{
		CHECK(std::string("humanoid") == RaceChangeIntentToString(RACE_CHANGE_INTENT_HUMANOID));
	}

	SECTION("animal intent has stable diagnostic text")
	{
		CHECK(std::string("animal") == RaceChangeIntentToString(RACE_CHANGE_INTENT_ANIMAL));
	}

	SECTION("unsupported intent has stable diagnostic text")
	{
		CHECK(std::string("unsupported") == RaceChangeIntentToString(RACE_CHANGE_INTENT_UNSUPPORTED));
	}
}

TEST_CASE("SelectRaceChangePath", "[ActionCore]")
{
	SECTION("animal intent with a template uses animal replacement")
	{
		CHECK(SelectRaceChangePath(RACE_CHANGE_INTENT_ANIMAL, true) == RACE_CHANGE_PATH_ANIMAL_REPLACEMENT);
	}

	SECTION("animal intent without a template falls back to in-place full-inventory path")
	{
		CHECK(SelectRaceChangePath(RACE_CHANGE_INTENT_ANIMAL, false) == RACE_CHANGE_PATH_IN_PLACE_FULL_INVENTORY);
	}

	SECTION("humanoid intent with an animal template uses full-inventory pivot")
	{
		CHECK(SelectRaceChangePath(RACE_CHANGE_INTENT_HUMANOID, true) == RACE_CHANGE_PATH_IN_PLACE_FULL_INVENTORY);
	}

	SECTION("humanoid intent without an animal template uses armour-only path")
	{
		CHECK(SelectRaceChangePath(RACE_CHANGE_INTENT_HUMANOID, false) == RACE_CHANGE_PATH_IN_PLACE_ARMOUR_ONLY);
	}

	SECTION("unsupported intent has no path even when a template exists")
	{
		CHECK(SelectRaceChangePath(RACE_CHANGE_INTENT_UNSUPPORTED, true) == RACE_CHANGE_PATH_NONE);
	}

	SECTION("unsupported intent has no path when no template exists")
	{
		CHECK(SelectRaceChangePath(RACE_CHANGE_INTENT_UNSUPPORTED, false) == RACE_CHANGE_PATH_NONE);
	}
}

TEST_CASE("RaceChangePathToString", "[ActionCore]")
{
	SECTION("armour-only path has stable diagnostic text")
	{
		CHECK(std::string("in-place-armour-only") == RaceChangePathToString(RACE_CHANGE_PATH_IN_PLACE_ARMOUR_ONLY));
	}

	SECTION("full-inventory path has stable diagnostic text")
	{
		CHECK(std::string("in-place-full-inventory") == RaceChangePathToString(RACE_CHANGE_PATH_IN_PLACE_FULL_INVENTORY));
	}

	SECTION("animal replacement path has stable diagnostic text")
	{
		CHECK(std::string("animal-replacement") == RaceChangePathToString(RACE_CHANGE_PATH_ANIMAL_REPLACEMENT));
	}

	SECTION("unknown paths report none")
	{
		CHECK(std::string("none") == RaceChangePathToString((RaceChangePath)999));
	}
}
