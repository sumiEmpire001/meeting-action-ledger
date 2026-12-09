#include "action_line.hpp"
#include <cctype>
namespace meeting {
static bool valid_date(const std::string& d) {
 if(d.size()!=10 || d[4]!='-' || d[7]!='-') return false;
 for(std::size_t i=0;i<d.size();++i) if(i!=4 && i!=7 && !std::isdigit(static_cast<unsigned char>(d[i]))) return false;
 int y=(d[0]-'0')*1000+(d[1]-'0')*100+(d[2]-'0')*10+d[3]-'0';
 int m=(d[5]-'0')*10+d[6]-'0', day=(d[8]-'0')*10+d[9]-'0';
 if(y<1 || m<1 || m>12) return false;
 const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
 int max=days[m-1]; bool leap=(y%4==0 && (y%100!=0 || y%400==0)); if(m==2 && leap) max=29;
 return day>=1 && day<=max;
}
bool parse_action_line(const std::string& s, std::size_t n, Proposal& out) {
 const std::string prefix="ACTION [";
 if(n==0 || s.compare(0,prefix.size(),prefix)!=0) return false;
 auto close=s.find("]: ",prefix.size()); if(close==std::string::npos) return false;
 std::string owner=s.substr(prefix.size(),close-prefix.size());
 if(owner.empty() || owner.size()>80) return false;
 auto duepos=s.find(" | due=",close+3);
 std::string action=s.substr(close+3,duepos==std::string::npos?std::string::npos:duepos-(close+3));
 if(action.empty() || action.size()>500) return false;
 std::string due;
 if(duepos!=std::string::npos) { due=s.substr(duepos+7); if(!valid_date(due)) return false; }
 for(char c:owner) if(static_cast<unsigned char>(c)<32) return false;
 for(char c:action) if(static_cast<unsigned char>(c)<32 && c!='\t') return false;
 out.owner=owner; out.action=action; out.due=due; out.line=n; return true;
}
}
