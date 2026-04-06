## File Parser
This program accepts a file path and list of keywords to find on the specified file. After parsing, the user gets to choose if they wish to end the program or not. If the user chooses to end the program, the total parsing time for each job is displayed. For example, if the user wishes to look for the words "apple" and "orange" on /home/user/sample.txt, the program prompt will look something like this:

```
Enter file path: /home/user/sample.txt
Enter keywords to search (separated by commas): apple,orange
Searching....
Done!
====
apple: 5 times
orange: 5 times
====
Do you wish to parse a new file (Y/N): N
Parse time for "apple,orange" in /home/user/sample.txt: 3.0secs
```

### Requirements
- Program should accept a a file path.
- Program should accept keywords to search, separated by commas
- Program should check if file is valid/existing, and if the format of the keywords to search is valid. If file does not exist/keywords to search format is invalid, inform the user. ~~Do not proceed to parsing unless correct parameters are obtained.~~  At this point stop the program.
- Animate "Searching...", but display this text only if search will not finish within 1 second.
- After parsing, ask if user wants to parse a new file. If user does not wish to parse a new file, display parse time for all search jobs.

#### Future
- read the file path and search keywords from a text file instead of asking for user input (switching via CMakelists flag)
- toggle between exact match and partial match
