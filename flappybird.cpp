#include <iostream>
#include <chrono>
#include <thread>
#include <windows.h>
#include <vector>
#include <atomic>

using namespace std;



vector<int> spawn = {20, 40, 60};
vector<vector<int>> matrix = {};
atomic<int> gamestate = 1;


void init() {
    for (int i = 0; i < 30; i++) {
        vector<int> line = {};
        for (int j = 0; j < 75; j++) {
            line.push_back(0);
        }
        matrix.push_back(line);
    }

    
}
void _sleep_(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

class column {
    public:
    int coordx;
    int coordy;

    std::string column_type;

    vector<vector<int>> to_render = {};
};
class bird {
    public:
    vector<vector<int>> to_render = {{13, 14, 15},{13, 14, 15}};
    int acceleration;
    int y = 13;
};
bird bird1;

vector<vector<column>> active = {};
void construct(column &p, int len) {
    for (int i = 0; i < len; i++) {
        vector<int> line = {};
        for (int j = 0; j < 7; j++) {
            line.push_back(j);
        }
        p.to_render.push_back(line);
    }
   
} 


void render() {
    for (vector<int> i : matrix) {
        for (int j : i) {
            std::cout << j << " ";
        }
        std::cout << "\n";
    }
    

}
void render_pipe(vector<column>& t, int length1) {
  for (column& p : t) {
    if (p.column_type == "top") {
    int y = 0;
    for (vector<int> i : p.to_render) {
        for (int x : i) {
            matrix[y][x] = 2;
        }
        y++;
    }
  }
    if (p.column_type == "down") {
        int y = 0;
        int center = (matrix.size() - 1) / 2;
        int disto = center - 10;
        for (vector<int> i : p.to_render) {
            for (int x : i) {
                matrix[y + length1 + 8][x] = 2;
            }
            y++;
        }
    }
   }
}


void spawn_pipes() {
    int random = rand() % 4;
        column newpipe;
        newpipe.column_type = "top";
        int height1 = rand() % 15;
        int height2 = matrix.size() - height1 - 8;
        construct(newpipe, height1);
        for (vector<int>& t : newpipe.to_render) {
            for (int& j : t) {
                j = j + spawn[2];
            }
        }
        column newpipe2;
        newpipe2.column_type = "down";
        construct(newpipe2, height2);
        for (vector<int>& t : newpipe2.to_render) {
            for (int& j : t) {
                j = j + spawn[2];
            }
        }

        active.push_back({newpipe, newpipe2});
    }

void cursor_return() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleCursorPosition(hOut, {0, 0});
}
void matrix_clear() {
    cursor_return();
    for (vector<int> &i : matrix) {
        for (int &j : i) {
            j = 0;
        }
    }
    

}
void physics(bird& bird1) {
    int& y = bird1.y;
    y += bird1.acceleration;
}
int column_move(vector<column>& t, int direction) {
 for (column& p : t) {
  if (p.to_render[0].size() < 2) {
    return 0;
  }
    if (p.to_render[0][0] != 0 || direction > 0) {
    for (vector<int>& i : p.to_render) {
        for (int& j : i) {
            j = j + direction;
        }
    }}
    if (p.to_render[0][0] == 0 && direction < 0) {
        int iter = 0;
        for (vector<int>& i : p.to_render) {
            i.erase(i.begin());

            // if (iter == 6) {
            //     active.erase(active.begin() + ind);
                
            // } else {
            // iter++;
            // }
            
        }
    }

    // return 1;
    // active.erase(active.begin() + ind);
    // spawn_pipes();
    // return 0;
  
}
return 1;

}
void generate() {
    for (int i : spawn) { 
        column newpipe;
        newpipe.column_type = "top";
        int height1 = rand() % 15;
        int height2 = matrix.size() - height1 - 8;
        construct(newpipe, height1);
        column newpipe2;
        newpipe2.column_type = "down";
        construct(newpipe2, height2);
        vector<column> col1 = {newpipe, newpipe2};
        column_move(col1, i);

        active.push_back(col1);
    }
}
void render_bird() {
    int by = bird1.y;
    for (vector <int> p : bird1.to_render) {
        for (int t : p) {
            matrix[by][t] = 1;
        }
        by++;
    }
}
void jump(bird& b) {
    b.y -= 2;
}
void listener() {
    while (gamestate == 1) {
    if (GetAsyncKeyState(VK_SPACE) & 0x8000) {
        jump(bird1);
        _sleep_(100);
    }
}
}

void gameover() {
    while (gamestate == 1) {
        if (bird1.y < 2 || bird1.y > 28) {
            gamestate = 0;
        }
        if (matrix[bird1.y][16] == 2) {
            gamestate = 0;
        }
    }
}
void game() {
    thread key_input(listener);
    thread checkstate(gameover);
    while (gamestate == 1) {
        bird1.acceleration = 1;
        _sleep_(50);
        matrix_clear();
        for (int i = active.size() - 1; i >= 0; i--) {
            
            cursor_return();
            int next = column_move(active[i], -1);
            if (next == 1) { 
            render_pipe(active[i], active[i][0].to_render.size());
            

            } else {
                active.erase(active.begin() + i);
                spawn_pipes();
            }
            
        }
        physics(bird1);
        render_bird();
        render();
        
    }
    key_input.join();
    checkstate.join();
}
int main() {
    init();
    
    
    generate();
    _sleep_(2000);
    game();
    // for (vector<column> i : active) {
    //     render_pipe(i);
        
    // } 
    // render();

    
    // _sleep_(3000);
    
    return 0;
}