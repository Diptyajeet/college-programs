"""
Program : Unit testing
Idea    : Write small checks for your code, so you know at once when something breaks.
"""

import unittest


def is_prime(n):
    if n <= 1:
        return False
    return all(n % i != 0 for i in range(2, int(n ** 0.5) + 1))


class TestPrime(unittest.TestCase):
    # every function that starts with test_ runs by itself
    def test_primes(self):
        for n in [2, 3, 29, 97]:
            self.assertTrue(is_prime(n))

    def test_not_primes(self):
        for n in [4, 9, 25, 100]:
            self.assertFalse(is_prime(n))

    def test_small_numbers(self):           # always test the edge cases
        for n in [-5, 0, 1]:
            self.assertFalse(is_prime(n))


# In your own work, just write: unittest.main()
# Here we run the tests ourselves, to print a short report
tests = unittest.defaultTestLoader.loadTestsFromTestCase(TestPrime)
result = tests.run(unittest.TestResult())
print("Tests run:", result.testsRun)
print("Failed:", len(result.failures) + len(result.errors))
print("All tests passed" if result.wasSuccessful() else "Something is broken")

"""
OUTPUT
------
Tests run: 3
Failed: 0
All tests passed
"""
