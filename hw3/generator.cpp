#include <bits/stdc++.h>
using namespace std;

int vis_id[400001];

int main(int argc, char *argv[]) {
    srand(time(NULL));
    if( argc < 3 ) {
        cout << "[Error]: argv[1] or argv[2] is missing" << endl;
        return 0;
    }

    string output_file = argv[2];
    int q = stoi(argv[1]);
    ofstream fout(output_file);
    
    int upload_cnt = 2e5;
    
    while(1) {
        int num = rand() % 1000000000 + 1;
        string s = to_string(num);
        fout << s << "\n";
        bool ok = true;
        for(int i=0;i<s.size();i++) {
            if( ( s[i] - '0' ) % 2 != ( i + 1 ) % 2 ) {
                ok = false;
                break;
            }
        }

        if( ok == true ) {
            break;
        }
    }


    while(q--) {
        int opt = rand() % 4 + 1;

        if( opt == 1 && upload_cnt == 0 ) {
            opt = rand() % 3 + 2;
        }

        fout << opt << "\n";

        if( opt == 1 && upload_cnt > 0 ) {
            int n = rand() % upload_cnt + 1;
            if( n >= 5 ) n = 5;

            upload_cnt -= n;

            fout << n << "\n";

            for(int i=1;i<=n;i++) {
                int id = rand() % 400000 + 1;
                int coffee = rand() % 400000 + 1;
                int in = rand() % 400000 + 1;
                int out = rand() % 400000 + 1;

                if( in > out ) swap(in,out);
                fout << id << "-" << coffee << "-" << in << "-" << out << "\n";
                if( vis_id[id] == 1 ) {
                    i--;
                    continue;
                }
                vis_id[id] = 1;
            }
        }
        else if( opt == 2 ) {
            int n = rand() % 400000 + 1;
            fout << n << "\n";
        }
        else if( opt == 3 ) {
            int exist = rand() % 2;
            if( exist == 0 ) {
                int id;
                while( vis_id[id] == 1 ) {
                    id = rand() % 400000 + 1;
                }
                fout << id << "\n";
            }
            else {
                vector<int> id_list;
                for(int i=0;i<=400000;i++) if( vis_id[i] == 1 ) id_list.push_back(i);


                if( id_list.size() == 0 ) {
                    fout << "2025\n";
                    continue;
                }

                int id = id_list[rand() % id_list.size()];
                fout << id << "\n";

                int _id = rand() % 400000 + 1;
                while( vis_id[_id] == 1 ) {
                    _id = rand() % 400000 + 1;
                }

                int coffee = rand() % 400000 + 1;
                int in = rand() % 400000 + 1;
                int out = rand() % 400000 + 1;
                if( in > out ) swap(in,out);
                fout << _id << "-" << coffee << "-" << in << "-" << out << "\n";
                vis_id[_id] = 1;
                vis_id[id] = 0;
            }
        }
        else if( opt == 4 ) {
            int id = rand() % 400000 + 1;

            int exist = rand() % 2;
            if( exist == 0 ) {
                int id = rand() % 400000 + 1;
                fout << id << "\n";
                vis_id[id] = 0;
            }
            else {
                vector<int> v;
                for(int i=0;i<=400000;i++) if( vis_id[i] == 1 ) v.push_back(i);

                if( v.size() == 0 ) {
                    fout << "2025\n";
                    continue;
                }

                int id = v[rand() % v.size()];
                fout << id << "\n";

                vis_id[id] = 0;
            }
        }
    }

    fout << "5" << "\n";

    return 0;
}