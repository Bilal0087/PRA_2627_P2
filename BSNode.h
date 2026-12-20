#ifndef BSNODE
#define BSNODE

#include <ostream>

using namespace std;


template <typename T>
class BSNode{
	private:

	T elem;
BSNode<T>* left;
BSNode<T>* right;

	public:

BSNode (T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr){			// Constructor , mira nota c/c++ para conocer más sobre la cabecera 

this-> elem = elem;
this-> left= left;
this-> right= right;
}


friend ostream& operator<<(ostream& out, const BSNode<T>& bsn){
out<< bsn.elem << endl;

return out;
}

};

#endif
