#include "action_parser.hpp"
#include <cassert>
int main(){
 const std::string s="Notes\r\nACTION [Ada]: Review sample\r\nMaybe later\nACTION [Lin]: Ship demo";
 std::vector<actions::Proposal> p=actions::parse(s);
 assert(p.size()==2); assert(p[0].line==2); assert(p[0].owner=="Ada"); assert(p[0].action=="Review sample");
 assert(p[1].line==4 && p[1].owner=="Lin");
 assert(actions::parse("ACTION [x]: \n").empty());
}
