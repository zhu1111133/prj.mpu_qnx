#!/bin/bash
###                 !!!!WARNING!!!                    ###
#The script should be runned only on develop-vrte branch#
#########################################################
# Usage: ./get_delivery_notes.sh <output file>
# Example: ./get_delivery_notes.sh ./notes.txt

# Checking if all the arguments where received
if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <output file>"
    exit 1
fi

# Assigning the argument to a variable
outputFile=$1

#create a file where we save all the descriptions from commit A to commit B
gitlogFile="$(dirname "$outputFile")/gitlog.txt"

#here we assume that everyone has the repo on the origin remote...
git fetch origin
git pull origin develop-vrte
latest_common_commit=$(git merge-base origin/develop-vrte origin/main)
echo "----------------------------------------------------------------"
echo "Latest common commit between main and develop:"
echo "$(git show $latest_common_commit)"
echo "----------------------------------------------------------------"

#we use git log to get all the commits from the last commit, which is common
#between main and develop-vrte, to the last commit from develop-vrte and 
#saving them to gitlog.txt file
git log --format=fuller $latest_common_commit..HEAD > $gitlogFile

#defining the sections that we need to extract from all the descriptions
#in our case we need the first section of the commit description which contains the title of the PR
#and the Delivery Notes
start_text="Merged PR"
end_text="Checklist"
delimiter="---------------------------------------------------------"

# using awk to only extract from each commit, the title, delivery notes and the scope of the PR
awk -v start="$start_text" -v end="$end_text" -v delim="$delimiter" '
$0 ~ start { print; in_section=1; count=0; next }
$0 ~ end { in_section=0; print delim; next }
in_section {
    count++;
    if (count > 4 && $0 !~ end) print
}
' "$gitlogFile" > $outputFile

echo "Delivery notes saved in $outputFile"
