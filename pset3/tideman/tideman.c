#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2];

int pair_count;
int candidate_count;

// Function prototypes
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
bool cycle_exists(int starting_point, int winner, int loser);
void print_winner(void);

int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // Query for votes
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();
    return 0;
}

// Update ranks given a new vote
bool vote(int rank, string name, int ranks[])
{
    // check if the candidate name matches any one of the name in the array.
    // if it is a match, assigne the index of the candidate to the current rank.
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(name, candidates[i]) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }
    return false;
}

// Update preferences given one voter's ranks
void record_preferences(int ranks[])
{
    // loop through the ranks array
    // use the candidate indecis stored in two successive ranks to update the preferences
    for (int i = 0; i < candidate_count - 1; i++)
    {
        // The candidates are sorted in the order of ranks. This makes it easy.
        // every ith candidated is ranked higher than i+1th candidate.
        // the candidate i is pfefered over all the the following candidates.
        // candidate i gets as many votes as the number of candidates below him.
        for (int j = i + 1; j < candidate_count; j++)
        {
            preferences[ranks[i]][ranks[j]]++;
        }
    }

    return;
}

// Record pairs of candidates where one is preferred over the other
void add_pairs(void)
{
    pair_count = 0;
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            if (preferences[i][j] > preferences[j][i])
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
        }
    }
    return;
}

// Sort pairs in decreasing order by strength of victory
void sort_pairs(void)
{
    // make a temp variable for exchange
    // use selection sort.
    // find the largest strength in the un-sorted array and bring it to the front of the array.
    for (int i = 0; i < pair_count; i++)
    {
        pair big_pair = pairs[i];
        int big_pair_index = i;
        for (int j = i + 1; j < pair_count; j++)
        {
            // find the candidate witht a largest strength
            if (preferences[pairs[j].winner][pairs[j].loser] >
                preferences[big_pair.winner][big_pair.loser])
            {
                big_pair = pairs[j];
                big_pair_index = j;
            }
        }
        // purt the ith pair to the index where the big_pair was found.
        pairs[big_pair_index] = pairs[i];
        pairs[i] = big_pair;
    }
    return;
}

// Lock pairs into the candidate graph in order, without creating cycles
void lock_pairs(void)
{
    for (int i = 0; i < pair_count; i++)
    {
        int winner = pairs[i].winner;
        int loser = pairs[i].loser;
        locked[winner][loser] = true;
        // how to check the edge does not create a cycle?
        // if it has creted a cycle, following the loser index, on should eventually come back to
        // the winner index. recursion seems suitalbe.
        if (cycle_exists(winner, winner, loser) == true)
        {
            locked[winner][loser] = false;
        }
    }
    return;
}

// recursive algorithm to check no cycle is formed given a pair is set to true
// starting_point denotes the winner in the first iteration.
// In every iteration it is checked if any edges point to the starting point.
bool cycle_exists(int starting_point, int winner, int loser)
{
    if (locked[winner][loser] == false)
    {
        return false;
    }
    else if (locked[winner][loser] == true)
    {
        if (loser == starting_point)
        {
            return true;
        }
        else
        {
            for (int i = 0; i < candidate_count; i++)
            {
                if (cycle_exists(starting_point, loser, i) == true)
                {
                    return true;
                }
            }
            return false;
        }
    }
    else
    {
        printf("case unaccounted for");
        return true; // until it is proved that no cycle exist. Atlease one cycle exists.
    }
}

// Print the winner of the election
void print_winner(void)
{
    // have to look at the locked graph.
    // I can start looking from the top of the sorted pairs.
    // pick the winner of the pairs and check if the winnner has lost agains any one.
    for (int i = 0; i < candidate_count; i++)
    {
        bool losses = false;
        for (int j = 0; j < candidate_count; j++)
        {
            if (locked[j][i] == true)
            {
                losses = true;
                break;
            }
        }
        if (losses == false)
        {
            printf("%s\n", candidates[i]);
            break;
        }
    }
    return;
}
