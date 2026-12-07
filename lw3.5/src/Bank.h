#pragma once

#include "Economy.h"
#include "EconomyErrors.h"
#include <atomic>
#include <map>
#include <mutex>
#include <shared_mutex>

class Bank
{
public:
	explicit Bank(Money cash)
	{
		if (cash < 0)
		{
			throw std::invalid_argument("Can't initialize bank with negative cash sum");
		}

		m_cash = cash;
		m_lastAccountId = 0;
		m_operationsCount = 0;
	}

	Bank(const Bank&) = delete;
	Bank& operator=(const Bank&) = delete;

	void SendMoney(AccountId srcAccountId, AccountId dstAccountId, Money amount)
	{
		if (amount < 0)
		{
			throw std::out_of_range("Can't send negative amount of money");
		}
		
		std::shared_lock lock(m_accMutex);

		if (!m_accountBalances.count(srcAccountId) || !m_accountBalances.count(dstAccountId))
		{
			throw BankOperationError("Source or destination Account ID doesn't exist");
		}

		auto srcIt = m_accountBalances.find(srcAccountId);
		auto dstIt = m_accountBalances.find(dstAccountId);

		if (srcIt->second < amount)
		{
			throw BankOperationError("Can't send more money than src account has");
		}

		srcIt->second -= amount;
		dstIt->second += amount;

		m_operationsCount++;
	}

	[[nodiscard]] Money GetCash() const
	{
		return m_cash;
	}

	[[nodiscard]] size_t GetOperationsCount() const
	{
		return m_operationsCount;
	}

	[[nodiscard]] Money GetAccountBalance(AccountId accountId) const
	{
		std::shared_lock lock(m_accMutex);

		if (!m_accountBalances.contains(accountId))
		{
			throw BankOperationError("Account with id " + std::to_string(accountId) + " doesn't exist");
		}

		return m_accountBalances.find(accountId)->second;
	}

	Money WithdrawMoney(AccountId account, Money amount)
	{
		if (amount < 0)
		{
			throw std::out_of_range("Can't withdraw negative amount of money");
		}

		std::shared_lock lock(m_accMutex);

		if (!m_accountBalances.contains(account))
		{
			throw BankOperationError("Account doesn't exist");
		}

		auto balanceIt = m_accountBalances.find(account);
		if (balanceIt->second < amount)
		{
			throw BankOperationError("Can't withdraw amount more than balance");
		}

		balanceIt->second -= amount;
		m_cash += amount;

		m_operationsCount++;

		return amount;
	}

	void DepositMoney(AccountId account, Money amount)
	{
		if (amount < 0)
		{
			throw std::out_of_range("Can't deposit negative amount of money");
		}

		if (m_cash < amount)
		{
			throw BankOperationError("Can't deposit amount more than total cash");
		}

		std::shared_lock lock(m_accMutex);

		if (!m_accountBalances.count(account))
		{
			throw BankOperationError("Account doesn't exist");
		}

		auto balanceIt = m_accountBalances.find(account);

		balanceIt->second += amount;
		m_cash -= amount;

		m_operationsCount++;
	}

	[[nodiscard]] AccountId OpenAccount()
	{
		if (m_lastAccountId == std::numeric_limits<AccountId>::max())
		{
			throw BankOperationError("Couldn't open new account. Max account amount has reached");
		}

		std::unique_lock lock(m_accMutex);

		m_accountBalances.emplace(++m_lastAccountId, 0);

		return m_lastAccountId;
	}

	[[nodiscard]] Money CloseAccount(AccountId accountId)
	{
		std::unique_lock lock(m_accMutex);

		if (!m_accountBalances.contains(accountId))
		{
			throw BankOperationError("Can't close unexisting account");
		}

		auto it = m_accountBalances.find(accountId);
		m_cash += it->second;

		Money money = it->second;
		m_accountBalances.erase(it);

		return money;
	}

	Money BalancesSum() const
	{
		std::shared_lock lock(m_accMutex);
		Money total = 0;
		for (auto& [accountId, money] : m_accountBalances)
		{
			total += money;
		}

		return total;
	}

private:
	std::map<AccountId, std::atomic<Money>> m_accountBalances;
	Money m_cash;
	mutable std::shared_mutex m_accMutex;
	AccountId m_lastAccountId;
	std::atomic<size_t> m_operationsCount;
};