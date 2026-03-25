-- Journal des requetes SQL pour resoudre le mystere de Fiftyville
-- Objectif : trouver le voleur, sa destination et son complice

-- Etape 1 : Trouver le rapport de la scene de crime du 28 juillet 2021 dans la rue Humphrey Street
SELECT description FROM crime_scene_reports
WHERE year = 2021 AND month = 7 AND day = 28
AND street = 'Humphrey Street';

-- Etape 2 : Consulter les interviews de ce jour mentionnant la boulangerie (bakery)
SELECT name, transcript FROM interviews
WHERE year = 2021 AND month = 7 AND day = 28
AND transcript LIKE '%bakery%';

-- Etape 3 : Verifier les logs de securite de la boulangerie pour les voitures sorties
-- dans les 10 minutes suivant le vol (entre 10h15 et 10h25)
SELECT license_plate FROM bakery_security_logs
WHERE year = 2021 AND month = 7 AND day = 28
AND hour = 10 AND minute >= 15 AND minute <= 25
AND activity = 'exit';

-- Etape 4 : Verifier les retraits au distributeur de Leggett Street ce matin-la
SELECT account_number, amount FROM atm_transactions
WHERE year = 2021 AND month = 7 AND day = 28
AND atm_location = 'Leggett Street'
AND transaction_type = 'withdraw';

-- Etape 5 : Trouver les appels telephoniques de ce jour d'une duree inferieure a 60 secondes
SELECT caller, receiver FROM phone_calls
WHERE year = 2021 AND month = 7 AND day = 28
AND duration < 60;

-- Etape 6 : Trouver le premier vol quittant Fiftyville le 29 juillet (le lendemain du vol)
SELECT id, destination_airport_id, hour, minute FROM flights
WHERE origin_airport_id = (SELECT id FROM airports WHERE city = 'Fiftyville')
AND year = 2021 AND month = 7 AND day = 29
ORDER BY hour, minute
LIMIT 1;

-- Etape 7 : Trouver la ville de destination de ce vol
SELECT city FROM airports WHERE id = (
    SELECT destination_airport_id FROM flights
    WHERE origin_airport_id = (SELECT id FROM airports WHERE city = 'Fiftyville')
    AND year = 2021 AND month = 7 AND day = 29
    ORDER BY hour, minute
    LIMIT 1
);

-- Etape 8 : Trouver les passagers de ce vol
SELECT name FROM people
JOIN passengers ON people.passport_number = passengers.passport_number
WHERE flight_id = (
    SELECT id FROM flights
    WHERE origin_airport_id = (SELECT id FROM airports WHERE city = 'Fiftyville')
    AND year = 2021 AND month = 7 AND day = 29
    ORDER BY hour, minute
    LIMIT 1
);

-- Etape 9 : Croisement final - Trouver la personne qui remplit TOUTES les conditions :
-- 1) A quitte le parking de la boulangerie entre 10h15 et 10h25
-- 2) A fait un retrait au distributeur de Leggett Street
-- 3) A passe un appel court (< 60 secondes)
-- 4) Etait passager du premier vol du lendemain
SELECT name FROM people
WHERE license_plate IN (
    SELECT license_plate FROM bakery_security_logs
    WHERE year = 2021 AND month = 7 AND day = 28
    AND hour = 10 AND minute >= 15 AND minute <= 25
    AND activity = 'exit'
)
AND id IN (
    SELECT person_id FROM bank_accounts WHERE account_number IN (
        SELECT account_number FROM atm_transactions
        WHERE year = 2021 AND month = 7 AND day = 28
        AND atm_location = 'Leggett Street'
        AND transaction_type = 'withdraw'
    )
)
AND phone_number IN (
    SELECT caller FROM phone_calls
    WHERE year = 2021 AND month = 7 AND day = 28
    AND duration < 60
)
AND passport_number IN (
    SELECT passport_number FROM passengers WHERE flight_id = (
        SELECT id FROM flights
        WHERE origin_airport_id = (SELECT id FROM airports WHERE city = 'Fiftyville')
        AND year = 2021 AND month = 7 AND day = 29
        ORDER BY hour, minute
        LIMIT 1
    )
);

-- Le VOLEUR est : Bruce

-- Etape 10 : Trouver le complice (la personne que Bruce a appelee)
SELECT name FROM people WHERE phone_number = (
    SELECT receiver FROM phone_calls
    WHERE year = 2021 AND month = 7 AND day = 28
    AND duration < 60
    AND caller = (SELECT phone_number FROM people WHERE name = 'Bruce')
);

-- Le COMPLICE est : Robin
-- Le voleur S'EST ENFUI A : New York City
