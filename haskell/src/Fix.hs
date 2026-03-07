module Main where

import Data.Ratio ((%))
import Text.Printf (printf)

main :: IO ()
main = do
    putStrLn "Fixing floating-point errors with Data.Ratio (Rational)"
    putStrLn "======================================================="
    putStrLn ""

    -- 1) 0.1 + 0.2
    let a = 1 % 10
        b = 2 % 10
        s = a + b
    printf "1) 1/10 + 2/10 = %s = %.20f\n" (show s) (fromRational s :: Double)
    printf "   Equal to 3/10? %s\n\n" (if s == 3 % 10 then "yes" else "no" :: String)

    -- 2) 0.1 added 10 times
    let acc = sum (replicate 10 (1 % 10 :: Rational))
    printf "2) 1/10 added 10 times = %s = %.20f\n" (show acc) (fromRational acc :: Double)
    printf "   Equal to 1? %s\n\n" (if acc == 1 then "yes" else "no" :: String)

    -- 3) (1/3) * 3
    let x = 1 % 3 :: Rational
        y = x * 3
    printf "3) (1/3) * 3 = %s = %.20f\n" (show y) (fromRational y :: Double)
    printf "   Equal to 1? %s\n\n" (if y == 1 then "yes" else "no" :: String)

    -- 4) Associativity
    let p = 1 % (10^(7::Int)) :: Rational
        q = 1 % 1 :: Rational
        r = (-1) % 1 :: Rational
    printf "4) Associativity: (a + b) + c  vs  a + (b + c)\n"
    printf "   (a + b) + c = %s\n" (show ((p + q) + r))
    printf "   a + (b + c) = %s\n" (show (p + (q + r)))
