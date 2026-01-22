#include<bits/stdc++.h>
using namespace std;
using ll = long long;using vl = vector<ll>;
#define rep(i,N) for(ll i = 0;i < N;i++)
#define rep2(i,l,r) for(ll i = l;i < r;i++)
#define all(x) x.begin(),x.end()
#define len(x) ((ll)(x).size())
template <class T> inline bool chmax(T& M, const T& x) { if (M < x) { M = x; return true; } return false; }
template <class T> inline bool chmin(T& m, const T& x) { if (m > x) { m = x; return true; } return false; }
const ll INF = 1LL<<61; // 2.3e18
template <class T> using priority_queue_min = priority_queue<T, vector<T>, greater<T>>;
template <class T> void vin(vector<T> v){rep(i,len(v)) cin >> v[i];}
template <class T> void vout(vector<T> v){rep(i,len(v)) cout << v[i] << ((i != len(v)-1) ? ' ' : '\n');}
struct Nyan { Nyan() { cin.tie(nullptr); ios::sync_with_stdio(false); cout << fixed << setprecision(18); } } nyan;
void Yes(bool f = true){cout << (f ? "Yes" : "No") << endl;}
void No(){cout << "No" << endl;}
ll powll(ll a, ll n) {
    ll res = 1;
    while (n > 0) {
        if (n & 1) res = (res * a);
        if (n > 1) a = (a * a);
        n >>= 1;
    }
    return res;
}



using hand_t = array<int,5>;

array<double,1<<28> DP;
array<int,1<<28> choices;

map<hand_t,int> to_hands;
array<hand_t,252> hands;
array<int,252> hand_cnt;
array<array<double,252>,12> role_points;
array<array<int,252>,12> bonus_points;
array<vector<vector<pair<int,int>>>,252> hands_rolls;
array<vector<vector<int>>,252> hands_rolls_leave;

void precalc(){
    rep(i,1<<28){
        DP[i] = nan("");
    }
    vector<int> hand_p = {0,0,0,0,0,1,1,1,1,1};
    int cnt = 0;
    while(1){
        int tmp = 1;
        int now = 0;
        hand_t hand;
        rep(i,10){
            if(hand_p[i] == 0){
                hand[now] = tmp;
                now++;
            }else{
                tmp += 1;
            }
        }
        hands[cnt] = hand;
        to_hands[hand] = cnt;
        cnt++;
        if(!next_permutation(all(hand_p))){
            break;
        }
    }
    assert(cnt == 252);
}

void precalc2(){
    vector<int> hand_p = {0,0,0,0,0,1,1,1,1,1};
    int cnt = 0;
    while(1){
        int tmp = 1;
        int now = 0;
        hand_t hand;

        rep(i,10){
            if(hand_p[i] == 0){
                hand[now] = tmp;
                now++;
            }else{
                tmp += 1;
            }
        }
        set<vector<int>> alr;
        rep(bit,1<<5){
            vector<int> leave;
            rep(i,5){
                if(bit & (1<<i)){
                    leave.push_back(hand[i]);
                }
            }
            if(alr.contains(leave)) continue;
            alr.insert(leave);

            map<hand_t,int> mp;

            rep(x,powll(6,5-len(leave))){
                hand_t new_hand;
                rep(i,len(leave)){
                    new_hand[i] = leave[i];
                }

                ll y = x;
                rep2(i,len(leave),5){
                    new_hand[i] = y%6+1;
                    y /= 6;
                }
                sort(all(new_hand));
                mp[new_hand] += 1;
            }

            vector<pair<int,int>> tmp;
            for(auto [hand,cnt] : mp){
                tmp.push_back({to_hands[hand],cnt});
            }
            hands_rolls[cnt].push_back(tmp);
            hands_rolls_leave[cnt].push_back(leave);
        }
        cnt++;
        if(!next_permutation(all(hand_p))){
            break;
        }
    }
    assert(cnt == 252);
}

void precalc3(){
    vector<int> hand_p = {0,0,0,0,0,1,1,1,1,1};
    int cnt = 0;
    while(1){
        int tmp = 1;
        int now = 0;
        hand_t hand;
        rep(i,10){
            if(hand_p[i] == 0){
                hand[now] = tmp;
                now++;
            }else{
                tmp += 1;
            }
        }

        rep(i,12){
            role_points[i][cnt] = 0.0;
            bonus_points[i][cnt] = 0;
        }
            rep(j,5){
                role_points[hand[j]-1][cnt] += hand[j];
                bonus_points[hand[j]-1][cnt] += hand[j];
                role_points[6][cnt] += hand[j];
            }

            // フォーカード
            if((hand[1] == hand[2] && hand[2] == hand[3]) && ((hand[0] == hand[1]) || (hand[3] == hand[4]))){
                role_points[7][cnt] += role_points[6][cnt];
            }

            // フルハウス
            if(((hand[0] == hand[1]) && (hand[1] == hand[2]) && (hand[3] == hand[4])) || ((hand[0] == hand[1]) && (hand[2] == hand[3]) && (hand[3] == hand[4]))){
                role_points[8][cnt] += role_points[6][cnt];
            }
            set<int> st(all(hand));
            // Sストレート
            bool f = false;
            rep2(start,1,4){
                bool tmp = true;
                rep(add,4){
                    if(!st.contains(start+add)){
                        tmp = false;
                    }
                }
                if(tmp){
                    f = true;
                }
            }
            if(f){
                role_points[9][cnt] = 15.0;
            }

            // Bストレート
            f = false;
            rep2(start,1,3){
                bool tmp = true;
                rep(add,5){
                    if(!st.contains(start+add)){
                        tmp = false;
                    }
                }
                if(tmp){
                    f = true;
                }
            }
            if(f){
                role_points[10][cnt] = 30.0;
            }

            // ヨット
            if(len(st) == 1){
                role_points[11][cnt] = 50.0;
            }
        cnt++;
        if(!next_permutation(all(hand_p))){
            break;
        }
    }
    assert(cnt == 252);
}

void precalc4(){
    rep(i,252){
        hand_cnt[i] = 0;
    }
    rep(i,powll(6,5)){
        ll x = i;
        hand_t hand;
        rep(j,5){
            hand[j] = x%6+1;
            x/=6;
        }
        sort(all(hand));

        hand_cnt[to_hands[hand]] += 1;
    }
}

// ヨット
// 状態としては、どこの役を埋めたのか 2^12 状態 12bit
// ボーナス点を何点稼いだか 64状態 6bit
// 現在何投目か 3状態 2bit
// 出目の状態 252状態 8bit
// 2^28状態を持つ。

int alr_cnt = 0;

double dfs(ll score_bit,ll bonus_point,ll cnt,ll hand){
    
    if(score_bit == ((1<<12)-1)){
        if(bonus_point == 63){
            return 35.0;
        }else{
            return 0.0;
        }
    }
    ll bit = (score_bit<<16) | (bonus_point<<10) | (cnt<<8) | (hand);
    
    if(!isnan(DP[bit])){
        return DP[bit];
    }
    choices[bit] = -1;
    double result = -numeric_limits<double>::infinity();

    // ここで決定
    rep(i,12){
        if ((score_bit & (1<<i)) == 0){
            double tmp = 0.0;
            rep(h,252){
                tmp += (role_points[i][hand] + dfs(score_bit | (1<<i),min(63LL,bonus_point+bonus_points[i][hand]),0,h))*hand_cnt[h];
            }
            if(chmax(result,tmp/7776)){
                choices[bit] = i;
            }
        }
    }
    if(cnt != 2){
        // もう一回
        for(int i = 0;i < len(hands_rolls[hand]);i++){
            auto select = hands_rolls[hand][i];
            double tmp = 0.0;
            int cnt_sum = 0;
            for(auto [hand,c] : select){
                tmp += dfs(score_bit,bonus_point,cnt+1,hand)*c;
                cnt_sum += c;
            }
            tmp /= cnt_sum;
            if(chmax(result,tmp)){
                choices[bit] = 12+i;
            }
        }
    }
    DP[bit] = result;
    alr_cnt += 1;

    if(alr_cnt % 1000000 == 0){
        cout << alr_cnt << endl;
    }
    return result;
}

// DPの結果をファイルとして出力、読み込み
template<typename T> void save_dp_table(string filename,const array<T,1<<28>& table) {
    ofstream ofs(filename, ios::binary);
    ofs.write(reinterpret_cast<const char*>(table.data()), table.size() * sizeof(T));
}
template<typename T> void load_dp_table(string filename,array<T,1<<28>& table) {
    ifstream ifs(filename, ios::binary);
    ifs.seekg(0, ios::end);
    size_t filesize = ifs.tellg();
    ifs.seekg(0, ios::beg);
    ifs.read(reinterpret_cast<char*>(table.data()), expected_size);
}


vector<pair<double,int>> dfs2(ll score_bit,ll bonus_point,ll cnt,ll hand){
    
    if(score_bit == ((1<<12)-1)){
        return {};
    }
    ll bit = (score_bit<<16) | (bonus_point<<10) | (cnt<<8) | (hand);
    choices[bit] = -1;
    vector<pair<double,int>> result;

    // ここで決定
    rep(i,12){
        if ((score_bit & (1<<i)) == 0){
            double tmp = 0.0;
            rep(h,252){
                tmp += (role_points[i][hand] + dfs(score_bit | (1<<i),min(63LL,bonus_point+bonus_points[i][hand]),0,h))*hand_cnt[h];
            }
            result.push_back({tmp/7776,i});
        }
    }
    if(cnt != 2){
        // もう一回
        for(int i = 0;i < len(hands_rolls[hand]);i++){
            auto select = hands_rolls[hand][i];
            double tmp = 0.0;
            int cnt_sum = 0;
            for(auto [hand,c] : select){
                tmp += dfs(score_bit,bonus_point,cnt+1,hand)*c;
                cnt_sum += c;
            }
            tmp /= cnt_sum;
            result.push_back({tmp,i+12});
        }
    }
    return result;
}


string choice_to_string(int hand,int c){
    string result = "";
    if(c < 12){
        vector<string> strs = {"エース","ドゥース","トレイ","フォー","ファイブ","シックス","チョイス","フォーダイス","フルハウス","Sストレート","Bストレート","ヨット"};
        result += strs[c] +"を選択します";
    }else{
        ll t = c-12;
        auto leave = hands_rolls_leave[hand][t];
        result += "もう一回投げます。";
        if(len(leave) > 0){
            for(auto l : leave){
                result += to_string(l) + " ";
            }
            result += "を残します。";
        }else{
            result += "すべてを振りなおします。";
        }
        
    }
    return result;
}



int main(){
    precalc();
    precalc2();
    precalc3();
    precalc4();

    load_dp_table("DP_save",DP);
    load_dp_table("CHOICE_save",choices);
    
    double tmp = 0.0;
    rep(h,252){
        tmp += dfs(0,0,0,h)*hand_cnt[h];
    }

    cout << tmp/7776 << endl;

    while(1){
        cout << "埋まっている役のbitを上から長さ12の2進数で入力してください" << endl;
        string bit_s;
        cin >> bit_s;
        ll bit = 0;
        rep(i,12){
            if(bit_s[i] == '1'){
                bit |= (1<<i);
            }
        }

        cout << "現在のボーナス点対象の点の合計を入力してください" << endl;
        ll bonus;
        cin >> bonus;
        bonus = min(63LL,bonus);
        cout << "現在のハンドを入力してください。" << endl;
        hand_t hand;
        rep(i,5){
            cin >> hand[i];
        }
        sort(all(hand));
        cout << "現在何投目か選択してください。" << endl;
        ll cnt;
        cin >> cnt;
        auto ranking = dfs2(bit,bonus,cnt,to_hands[hand]);
        sort(all(ranking));
        ll hand_int = to_hands[hand];
        for(int i = 0;i < len(ranking);i++){
            auto [E,c] = ranking[i];
            cout << choice_to_string(hand_int,c) << "期待値 : " << E << endl;
        }
    }
}