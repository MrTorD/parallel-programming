#pragma once

#include "Bank.h"
#include "EconomyMember.h"
#include "MembersData.h"
#include <chrono>
#include <set>

class City
{
public:
	City(const std::vector<MemberData>& membersData, const std::set<MemberKey>& membersWithoutAcc, Money cashPerPerson, bool IsParallel, bool isLoud);

	std::ostream& StartSimulation(std::ostream& output, std::chrono::seconds duration);
	std::ostream& PrintSimulationResult(std::ostream& output) const;

	Money CountCash() const;

private:
	static MembersMap CreateMembers(const std::vector<MemberData>& membersData, Money cashPerPerson);

	void OpenAccounts(const std::set<MemberKey>& excludedMembers);
	std::ostream& PrintMemberMoney(std::ostream& output, const EconomyMember& member);

	void DoAction(MemberKey key, const EconomyMember& member, std::ostream& output);
	std::ostream& SimulateMove(std::ostream& output);

	bool m_isParallel;
	bool m_isLoud;
	MembersMap m_members;
	Bank m_bank;
	int m_currDay;
	Money m_startCapital;
	std::chrono::steady_clock::time_point m_prevTime;
};