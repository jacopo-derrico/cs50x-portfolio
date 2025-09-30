-- Keep a log of any SQL queries you execute as you solve the mystery.
-- look for description
SELECT description FROM crime_scene_reports WHERE year = 2024 AND month = 7 AND day = 28 AND street = 'Humphrey Street';
-- check who used ATM that dday in Leggett Street
SELECT * FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street'));
-- look who called who + name of receiver on that day
SELECT caller, receiver, name FROM phone_calls AS numbers JOIN people AS names ON numbers.receiver = names.phone_number WHERE caller IN (SELECT phone_number FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street'))) AND year = 2024 AND month = 7 AND day = 28;
-- check parking lot movement
SELECT * FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >=15 AND minute <= 25;
-- check parking lot movement + name of car owner
SELECT activity, plate.license_plate, name FROM bakery_security_logs AS plate JOIN people AS names ON plate.license_plate = names.license_plate WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >=15 AND minute <= 25;
-- look who called who + both names of caller and receiver on that day
SELECT caller, receiver, callNames.name AS 'name calling',  recNames.name AS 'name receiving' FROM phone_calls AS numbers JOIN people AS callNames ON numbers.caller = callNames.phone_number JOIN people AS recNames ON numbers.receiver = recNames.phone_number WHERE caller IN (SELECT phone_number FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street'))) AND year = 2024 AND month = 7 AND day = 28;
