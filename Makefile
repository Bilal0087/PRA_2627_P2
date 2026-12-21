bin/testTableEntry: testTableEntry.cpp TableEntry.h
	 mkdir -p bin
	 g++  testTableEntry.cpp -o bin/testTableEntry

bin/testHashTable: testHashTable.cpp HashTable.h  
	mkdir -p bin
	g++  testHashTable.cpp -o bin/testHashTable

bin/testBSTree: BSTree.h BSNode.h testBSTree.cpp
	mkdir -p bin
	g++  testBSTree.cpp -o bin/testHashTable

bin/testBSTreeDict: testBSTreeDict.cpp Dict.h BSTreeDict.h BSTree.h BSNode.h TableEntry.h
	mkdir -p bin
	g++ testBSTreeDict.cpp -o bin/testBSTreeDict

clean:
	rm -rf *.o *.gch *.pch bin
