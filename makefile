all:
	g++-15 -std=gnu++17 test_graph_example.cpp -o test_graph

run: all
	./test_graph

clean:
	rm -f test_graph
