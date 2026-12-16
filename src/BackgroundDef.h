

class BackgroundDef {
public:
	int width;
	int height;
	int tiles[];
	
	int getTile(int x, int y) {
		return tiles[y * width + x];
	}
	
};

