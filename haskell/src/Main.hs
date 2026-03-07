module Main where

import Text.Printf (printf)

main :: IO ()
main = do
    putStrLn "Floating-point arithmetic errors with small numbers"
    putStrLn "==================================================="
    putStrLn ""

    -- Addition: 0.1 + 0.2 != 0.3
    let a = 0.1 :: Float
        b = 0.2 :: Float
        s = a + b
    printf "1) 0.1 + 0.2 = %.20f\n" s
    printf "   Expected:    0.30000000000000000000\n"
    printf "   Equal to 0.3? %s\n\n" (if s == 0.3 then "yes" else "no" :: String)

    -- Repeated addition vs multiplication
    let acc = sum (replicate 10 (0.1 :: Float))
    printf "2) 0.1 added 10 times = %.20f\n" acc
    printf "   Expected:             1.00000000000000000000\n"
    printf "   Equal to 1.0? %s\n\n" (if acc == 1.0 then "yes" else "no" :: String)

    -- Subtraction cancellation
    let x = 1.0 / 3.0 :: Float
        y = x * 3.0
    printf "3) (1/3) * 3 = %.20f\n" y
    printf "   Equal to 1.0? %s\n\n" (if y == 1.0 then "yes" else "no" :: String)

    -- Associativity failure
    let p = 1e-7 :: Float
        q = 1.0 :: Float
        r = -1.0 :: Float
    printf "4) Associativity: (a + b) + c  vs  a + (b + c)\n"
    printf "   a=1e-7, b=1.0, c=-1.0\n"
    printf "   (a + b) + c = %.20f\n" ((p + q) + r)
    printf "   a + (b + c) = %.20f\n" (p + (q + r))
