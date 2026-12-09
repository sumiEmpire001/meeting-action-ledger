#include "action_line.hpp"
#include <cassert>
int main(){
 meeting::Proposal p;
 assert(meeting::parse_action_line("ACTION [Ada]: Review fixtures | due=2028-02-29",1,p));
 assert(p.owner=="Ada" && p.action=="Review fixtures" && p.due=="2028-02-29" && p.line==1);
 assert(!meeting::parse_action_line("Maybe do this",2,p));
 assert(!meeting::parse_action_line("ACTION []: Missing owner",3,p));
 assert(!meeting::parse_action_line("ACTION [Ada]: Bad date | due=2027-02-29",4,p));
 assert(!meeting::parse_action_line("ACTION [Ada]: ",5,p));
}
