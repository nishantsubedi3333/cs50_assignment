import csv
import sys


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


def main():

    # Check for command-line usage
    argv = sys.argv[1:]
    argc = len(argv)
    if (argc != 2):
        print("Inavlid use case")
        return

    # Read database file into a variable
    rows = []
    dnas = []
    with open(argv[0], 'r') as f:
        reader = csv.DictReader(f)
        dnas = reader.fieldnames[1:]
        for row in reader:
            rows.append(row)

    # Read DNA sequence file into a variable
    with open(argv[1], 'r') as f:
        sequence = f.read()

    # Find longest match of each STR in DNA sequence
    long_runs = {}
    for dna in dnas:
        long_runs[dna] = str(longest_match(sequence, dna))

    # Check database for matching profiles
    found = 0

    # Checking for match in the database
    for data in rows:
        is_match = True
        for dna in dnas:
            if long_runs[dna] != data[dna]:
                is_match = False
                break
        if is_match:
            found = 1
            print(data['name'])
            break

    if not found:
        print("No match")

    return


main()
