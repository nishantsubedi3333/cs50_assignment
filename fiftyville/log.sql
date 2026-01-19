-- Keep a log of any SQL queries you execute as you solve the mystery.

.tables
.schema airports
.schema crime_scene_reports
.schema people
.schema atm_transactions
.schema flights
.schema phone_calls
.schema bakery_security_logs
.schema interviews
.schema bank_accounts
.schema passengers

SELECT description FROM crime_scene_reports WHERE year = 2024 AND month = 7 AND day = 28 AND street = 'Humphrey Street';

SELECT name, transcript FROM interviews WHERE year = 2024 AND month = 7 AND day = 28 AND transcript LIKE '%bakery%';

SELECT T2.name FROM bakery_security_logs AS T1 JOIN people AS T2 ON T1.license_plate = T2.license_plate WHERE T1.year = 2024 AND T1.month = 7 AND T1.day = 28 AND T1.hour = 10 AND T1.minute >= 15 AND T1.minute <= 25 AND T1.activity = 'exit';

SELECT T3.name FROM atm_transactions AS T1 JOIN bank_accounts AS T2 ON T1.account_number = T2.account_number JOIN people AS T3 ON T2.person_id = T3.id WHERE T1.year = 2024 AND T1.month = 7 AND T1.day = 28 AND T1.atm_location = 'Leggett Street' AND T1.transaction_type = 'withdraw';

SELECT T2.name FROM phone_calls AS T1 JOIN people AS T2 ON T1.caller = T2.phone_number WHERE T1.year = 2024 AND T1.month = 7 AND T1.day = 28 AND T1.duration < 60;

SELECT id FROM airports WHERE city = 'Fiftyville';

SELECT
    id,
    destination_airport_id --4
FROM
    flights
WHERE
    origin_airport_id = 8
    AND year = 2024
    AND month = 7
    AND day = 29
ORDER BY
    hour ASC, minute ASC
LIMIT 1;


SELECT
    T2.name
FROM
    passengers AS T1
JOIN
    people AS T2
ON
    T1.passport_number = T2.passport_number
WHERE
    T1.flight_id = 36
    AND T2.name IN ('Bruce', 'Diana', 'Iman', 'Luca');


SELECT
    T1.receiver
FROM
    phone_calls AS T1
JOIN
    people AS T2
ON
    T1.caller = T2.phone_number
WHERE
    T2.name = 'Bruce' --This guy
    AND T1.year = 2024
    AND T1.month = 7
    AND T1.day = 28
    AND T1.duration < 60;



SELECT T1.receiver FROM phone_calls AS T1 JOIN people AS T2 ON T1.caller = T2.phone_number WHERE T2.name = 'Luca' AND T1.year = 2024 AND T1.month = 7 AND T1.day = 28 AND T1.duration < 60;


SELECT name FROM people WHERE phone_number = '(375) 555-8161';

SELECT city FROM airports WHERE id = 4;

