-- Keep a log of any SQL queries you execute as you solve the mystery.

-- the theft took place on July 28, 2024 and that it took place on Humphrey Street.

SELECT * FROM crime_scene_reports WHERE year = 2024 AND month = 7 AND  day = 28 AND street = 'Humphrey Street';

-- Theft took place at 10:15am at the Humphrey Street bakery. Interviews three witnesses who were present at the time – each of their interview transcripts mentions the bakery.

SELECT * FROM interviews WHERE transcript LikE '%bakery%' AND year = 2024 AND month = 7 AND day = 28;

-- Ruth: Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away. If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.
-- Eugene: I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.
-- Raymond: As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other end of the phone to purchase the flight ticket.

-- searching for cars that left the Humphrey Street bakery parking lot between 10:15 and 10:25 of 28th of July 2024
SELECT * FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND MINUTE <= 25;


-- get the names of all the people according to license_plate
SELECT * FROM people WHERE license_plate IN (
SELECT license_plate FROM bakery_security_logs WHERE year = 2024 AND month = 7 AND day = 28 AND hour = 10 AND minute >= 15 AND MINUTE <= 25);
/*
+--------+---------+----------------+-----------------+---------------+
|   id   |  name   |  phone_number  | passport_number | license_plate |
+--------+---------+----------------+-----------------+---------------+
| 221103 | Vanessa | (725) 555-4692 | 2963008352      | 5P2BI95       |
| 243696 | Barry   | (301) 555-4174 | 7526138472      | 6P58WS2       |
| 396669 | Iman    | (829) 555-5269 | 7049073643      | L93JTIZ       |
| 398010 | Sofia   | (130) 555-0289 | 1695452385      | G412CB7       |
| 467400 | Luca    | (389) 555-5198 | 8496433585      | 4328GD8       |
| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
| 560886 | Kelsey  | (499) 555-9472 | 8294398571      | 0NTHK55       |
| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
+--------+---------+----------------+-----------------+---------------+
*/




-- ######################################################################
-- looking at the records of people who withdrew mony from ATM on Leggett Street between 5:00 and 10:15 on 28 July 2024
SELECT * FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw';


-- get the names of the people who made the transaction
SELECT * FROM people WHERE id IN (
    SELECT person_id FROM bank_accounts WHERE account_number IN (
        SELECT account_number FROM atm_transactions WHERE year = 2024 AND month = 7 AND day = 28 AND atm_location = 'Leggett Street' AND transaction_type = 'withdraw'
    )
);
/*
+--------+---------+----------------+-----------------+---------------+
|   id   |  name   |  phone_number  | passport_number | license_plate |
+--------+---------+----------------+-----------------+---------------+
| 395717 | Kenny   | (826) 555-1652 | 9878712108      | 30G67EN       |
| 396669 | Iman    | (829) 555-5269 | 7049073643      | L93JTIZ       |
| 438727 | Benista | (338) 555-6650 | 9586786673      | 8X428L0       |
| 449774 | Taylor  | (286) 555-6063 | 1988161715      | 1106N58       |
| 458378 | Brooke  | (122) 555-4581 | 4408372428      | QX4YZN3       |
| 467400 | Luca    | (389) 555-5198 | 8496433585      | 4328GD8       |
| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
+--------+---------+----------------+-----------------+---------------+
*/

-- calls that lasted for less than a minute during the time of robbery
SELECT * FROM phone_calls WHERE year = 2024 AND month = 7 AND day = 28 AND duration <= 60;


-- get the names of the people who made there calls.
SELECT * FROM people WHERE phone_number IN (
    SELECT caller FROM phone_calls WHERE year = 2024 AND month = 7 AND day = 28 AND duration <= 60
);
/*
+--------+---------+----------------+-----------------+---------------+
|   id   |  name   |  phone_number  | passport_number | license_plate |
+--------+---------+----------------+-----------------+---------------+
| 395717 | Kenny   | (826) 555-1652 | 9878712108      | 30G67EN       |
| 398010 | Sofia   | (130) 555-0289 | 1695452385      | G412CB7       |
| 438727 | Benista | (338) 555-6650 | 9586786673      | 8X428L0       |
| 449774 | Taylor  | (286) 555-6063 | 1988161715      | 1106N58       |
| 514354 | Diana   | (770) 555-1861 | 3592750733      | 322W7JE       |
| 560886 | Kelsey  | (499) 555-9472 | 8294398571      | 0NTHK55       |
| 561160 | Kathryn | (609) 555-5876 | 6121106406      | 4ZY7I8T       |
| 686048 | Bruce   | (367) 555-5533 | 5773159633      | 94KL13X       |
| 907148 | Carina  | (031) 555-6622 | 9628244268      | Q12B3Z3       |
+--------+---------+----------------+-----------------+---------------+
*/


-- ########################################################################
-- A flight ticket that was booked on 28 July 2024 (could be close to 10:15) with departure date 29 July 2024 AND departure AIRPORT fiftyville
SELECT * FROM passengers WHERE flight_id IN (
    SELECT id FROM flights WHERE year = 2024 AND month = 7 AND day = 29 AND origin_airport_id IN (
        SELECT id FROM airports WHERE city = 'Fiftyville'
        )
);


-- get the names of all the passangers in the above list
SELECT * FROM people WHERE passport_number IN (
    SELECT passport_number FROM passengers WHERE flight_id IN (
        SELECT id FROM flights WHERE year = 2024 AND month = 7 AND day = 29 AND origin_airport_id IN (
            SELECT id FROM airports WHERE city = 'Fiftyville'
        )
    )
);
/*
+--------+-----------+----------------+-----------------+---------------+
|   id   |   name    |  phone_number  | passport_number | license_plate |
+--------+-----------+----------------+-----------------+---------------+
| 205082 | Pamela    | (113) 555-7544 | 1050247273      | 5CIO816       |
| 210245 | Jordan    | (328) 555-9658 | 7951366683      | HW0488P       |
| 210641 | Heather   | (502) 555-6712 | 4356447308      | NULL          |
| 251693 | Larry     | (892) 555-8872 | 2312901747      | O268ZZ0       |
| 253397 | Kristina  | (918) 555-2946 | 6131360461      | P743G7C       |
| 325548 | Brandon   | (771) 555-6667 | 7874488539      | R3G7486       |
| 341739 | Rebecca   | (891) 555-5672 | 6264773605      | NULL          |
| 354903 | Marilyn   | (568) 555-3190 | 7441135547      | 0R0FW39       |
| 395717 | Kenny     | (826) 555-1652 | 9878712108      | 30G67EN       |
| 398010 | Sofia     | (130) 555-0289 | 1695452385      | G412CB7       |
| 423393 | Carol     | (168) 555-6126 | 6128131458      | 81MNC9R       |
| 447494 | Dennis    | NULL           | 4149859587      | NULL          |
| 449774 | Taylor    | (286) 555-6063 | 1988161715      | 1106N58       |
| 458378 | Brooke    | (122) 555-4581 | 4408372428      | QX4YZN3       |
| 467400 | Luca      | (389) 555-5198 | 8496433585      | 4328GD8       |
| 514354 | Diana     | (770) 555-1861 | 3592750733      | 322W7JE       |
| 542503 | Michael   | (529) 555-7276 | 6117294637      | HOD8639       |
| 560886 | Kelsey    | (499) 555-9472 | 8294398571      | 0NTHK55       |
| 619074 | Matthew   | NULL           | 4195341387      | 31GVT84       |
| 626361 | Melissa   | (717) 555-1342 | 7834357192      | NULL          |
| 651714 | Edward    | (328) 555-1152 | 1540955065      | 130LD9Z       |
| 660982 | Thomas    | (286) 555-0131 | 6034823042      | WD5M8I6       |
| 676919 | Steven    | (195) 555-4173 | 1151340634      | 5VFD6G0       |
| 677698 | John      | (016) 555-9166 | 8174538026      | 4468KVT       |
| 682850 | Ethan     | (594) 555-6254 | 2996517496      | NAW9653       |
| 686048 | Bruce     | (367) 555-5533 | 5773159633      | 94KL13X       |
| 710572 | Richard   | NULL           | 7894166154      | 20Q418R       |
| 745650 | Sophia    | (027) 555-1068 | 3642612721      | 13FNH73       |
| 750165 | Daniel    | (971) 555-6468 | 7597790505      | FLFN3W0       |
| 753885 | Jennifer  | (911) 555-0229 | 7378796210      | 1K44SN8       |
| 757606 | Douglas   | (491) 555-2505 | 3231999695      | 1FW4EUJ       |
| 769190 | Charles   | (427) 555-0556 | 3915621712      | R12SA4D       |
| 788213 | Emily     | (406) 555-4440 | 6263461050      | Y340743       |
| 788911 | Gloria    | (973) 555-3809 | 2835165196      | O010420       |
| 809265 | Jose      | (914) 555-5994 | 9183348466      | NULL          |
| 952462 | Christian | NULL           | 2626335085      | 6CV51G1       |
| 953679 | Doris     | (066) 555-9701 | 7214083635      | M51FA04       |
+--------+-----------+----------------+-----------------+---------------+
*/

-- get the name of the people who withdrew form that Leggett Street ATM and whose car left from the bakery parking lot from 10:15 to 10:25 on 28 July 2024
-- and made a call on the same day lasting less than minute and was on the plane leving fiftyville on 29 July 2024

SELECT * FROM people
JOIN passengers ON people.passport_number = passengers.passport_number
JOIN flights ON passengers.flight_id = flights.id
JOIN airports ON flights.destination_airport_id = airports.id
WHERE people.id IN (
    SELECT person_id FROM bank_accounts
    WHERE account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = 2024
        AND month = 7
        AND day = 28
        AND atm_location = 'Leggett Street'
        AND transaction_type = 'withdraw'
    )
)AND people.id IN (
    SELECT id FROM people
    WHERE phone_number IN (
        SELECT caller FROM phone_calls
        WHERE year = 2024
        AND month = 7
        AND day = 28
        AND duration <= 60
    )
)AND people.id IN (
    SELECT id FROM people
    WHERE license_plate IN (
        SELECT license_plate FROM bakery_security_logs
        WHERE year = 2024
        AND month = 7
        AND day = 28
        AND hour = 10
        AND minute >= 15
        AND MINUTE <= 25
    )
)AND people.id IN (
    SELECT id FROM people
    WHERE passport_number IN (
        SELECT passport_number FROM passengers
        WHERE flight_id IN (
            SELECT id FROM flights
            WHERE year = 2024
            AND month = 7
            AND day = 29
            AND origin_airport_id IN (
                SELECT id FROM airports
                WHERE city = 'Fiftyville'
            )
        )
    )
)
AND year = 2024
AND month = 7
AND day = 29
ORDER BY day, hour;

-- The earliest flight is taken by bruce.
-- He flew to New Your City.

SELECT * FROM people
WHERE phone_number IN (
    SELECT receiver FROM phone_calls
    WHERE caller IN (
        SELECT phone_number FROM people
        WHERE name = 'Bruce'
    )AND year = 2024
    AND month = 7
    AND day = 28
    AND duration <= 60
);
