-- Keep a log of any SQL queries you execute as you solve the mystery.
-- look for description
SELECT description FROM crime_scene_reports WHERE year = 2024 AND month = 7 AND day = 28 AND street = 'Humphrey Street';
-- check transcript
SELECT transcript FROM interviews WHERE year = 2024 AND month = 7 AND day = 28;
-- check who used ATM that day in Leggett Street
SELECT * FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street'));
-- look who called who + name of receiver on that day
SELECT caller, receiver, name, duration FROM phone_calls AS numbers JOIN people AS names ON numbers.receiver = names.phone_number WHERE caller IN (SELECT phone_number FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street'))) AND year = 2024 AND month = 7 AND day = 28 AND duration < 60;
-- check parking lot movement
SELECT * FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >=15 AND minute <= 25;
-- check parking lot movement + name of car owner
SELECT activity, plate.license_plate, name FROM bakery_security_logs AS plate JOIN people AS names ON plate.license_plate = names.license_plate WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >=15 AND minute <= 25;
-- look who called who + both names of caller and receiver on that day
SELECT callNames.name AS 'name calling',  recNames.name AS 'name receiving' FROM phone_calls AS numbers JOIN people AS callNames ON numbers.caller = callNames.phone_number JOIN people AS recNames ON numbers.receiver = recNames.phone_number WHERE caller IN (SELECT phone_number FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street'))) AND year = 2024 AND month = 7 AND day = 28;
-- check flights departure time and arrival from people that used ATM in the morning
SELECT p.name, air.full_name AS dep, air.city AS dep, f.hour, f.minute, air2.full_name AS arr, air2.city AS arr FROM people AS p
JOIN passengers AS pass ON p.passport_number = pass.passport_number
JOIN flights AS f ON pass.flight_id = f.id
JOIN airports AS air ON f.origin_airport_id = air.id
JOIN airports AS air2 ON f.destination_airport_id = air2.id
WHERE p.id IN (SELECT id FROM people WHERE id IN (SELECT person_id FROM bank_accounts WHERE account_number IN (SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street')))
AND air.city = 'Fiftyville'
AND f.year = 2024 AND f.month = 7 AND f.day = 29;
-- intersect people with phone calls, license plate and ATM transaction to narrow list
SELECT DISTINCT name FROM people AS p
JOIN phone_calls AS ph ON p.phone_number = ph.caller
JOIN bakery_security_logs AS park ON p.license_plate = park.license_plate
WHERE p.id IN
(SELECT person_id FROM bank_accounts WHERE account_number IN
(SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'))
AND caller IN (SELECT phone_number FROM people WHERE id IN
(SELECT person_id FROM bank_accounts WHERE account_number IN
(SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street')))
AND ph.year = 2024 AND ph.month = 7 AND ph.day = 28 AND ph.duration < 60
AND park.year = 2024 AND park.month = 7 AND park.day = 28 AND park.hour = 10 AND park.minute >= 15 AND park.minute <= 25 AND park.activity = 'exit';
-- earliest flight between last 2 results
