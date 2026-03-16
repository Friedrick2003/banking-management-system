# Nexus Banking — Design Notes

## Class Relationships

```
NexusBank
 ├─ owns: unordered_map<string, User>
 ├─ owns: unordered_map<string, Account>
 ├─ owns: unordered_map<string, string>  (emailIndex)
 └─ uses: Analytics (static methods)

User
 ├─ has: vector<string> accountIDs  (references into Bank's account map)
 └─ stores: hashed PIN, lock state, failedAttempts

Account
 ├─ has: vector<Transaction>
 ├─ has: vector<VirtualCard>
 ├─ has: vector<string> coOwnerIDs  (joint accounts)
 └─ owns: balance, currency, freeze state

Transaction
 └─ value type — no ownership, stored by value in Account

VirtualCard
 └─ value type — stored by value in Account

Analytics
 └─ stateless — all methods are static, operate on passed-in data
```

## Data Flow: Transfer

```
User selects Transfer
  -> Bank validates fromAccount ownership
  -> Bank validates toAccount exists
  -> Bank checks from.balance >= amount
  -> convertCurrency(amount, from.currency, to.currency)
  -> from.addTransferOut(amount, toID)
       -> balance -= amount
       -> records Transaction(TRANSFER_OUT)
  -> to.addTransferIn(convertedAmount, fromID)
       -> balance += convertedAmount
       -> records Transaction(TRANSFER_IN)
```

## Security Model

- PINs are never stored in plain text
- hashPIN() uses std::hash with a static salt ("nexus_salt_2025")
  Note: For production, replace with bcrypt or Argon2
- 3 consecutive wrong PINs locks the account
- Only admins can unlock users
- Frozen accounts block all withdrawals and outbound transfers

## Extending the System

### Add a new account type
1. Add entry to `AccountType` enum in `Account.h`
2. Update `accountTypeStr()` in `Account.h`
3. Handle new type in `NexusBank::openAccount()` in `Bank.cpp`

### Add a new currency
1. Add entry to `Currency` enum in `Currency.h`
2. Update `currencyStr()` in `Currency.h`
3. Add exchange rate in `exchangeRates()` in `Currency.h`

### Add persistent storage
1. Implement `Bank::saveToFile(const string& path)` — serialize maps to JSON/CSV
2. Implement `Bank::loadFromFile(const string& path)` — deserialize on startup
3. Call load in constructor, save after every mutating operation

### Add interest calculations
1. Add `interestRate` field to `Account`
2. Add `Account::applyMonthlyInterest()` method
3. Call from a scheduled task or on login

## Future Improvements
- File/database persistence (SQLite recommended)
- bcrypt PIN hashing
- Loan management module
- Scheduled recurring payments
- Email notifications (SMTP integration)
- REST API layer (use cpp-httplib)
- Multi-threading with mutex guards on account operations
