// DH2323 Lab 1
// Introduction lab that covers:
// * SDL2 (https://www.libsdl.org/)
// * C++, std::vector and glm::vec3 (https://glm.g-truc.net)
// * 2D graphics
// * Plotting pixels
// * Video memory
// * Color representation
// * Linear interpolation

#include <iostream>
#include <glm/glm.hpp>
#include <vector>
#include "SDL2Auxiliary.h"

using namespace std;
using glm::vec3;

// ---------------------------------------------------------
// GLOBAL VARIABLES
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;
vec3 topLeft(1,0,0); // red
vec3 topRight(0,0,1); // blue
vec3 bottomLeft(0,1,0); // green
vec3 bottomRight(1,1,0); // yellow
vector<vec3> leftSide( SCREEN_HEIGHT );
vector<vec3> rightSide( SCREEN_HEIGHT );
SDL2Aux *sdlAux;
vector<vec3> stars( 1000 ); // start field
float r = float(rand()) / float(RAND_MAX); // star field

int t = 0; // t for time
// ---------------------------------------------------------
// FUNCTION DECLARATIONS

void DrawStarField();
void InitStars();
void Draw();
void Update();
// 2.2
void Interpolate( vec3 a, vec3 b, vector<vec3>& result );

// ---------------------------------------------------------

	// FUNCTION DEFINITIONS

	int main(int argc, char* argv[])
	{
	// task 2.2
	// vector<vec3> result( 4 );
	// vec3 a(1,4,9.2);
	// vec3 b(4,1,9.8);
	// Interpolate( a, b, result );
	// for( int i=0; i<result.size(); ++i )
	// {
	// cout << "( "
	// << result[i].x << ", "
	// << result[i].y << ", "
	// << result[i].z << " ) ";
	// }

	// vector<float> result( 10 ); // Create a vector width 10 floats
	// Interpolate( 5, 14, result ); // Fill it with interpolated values
	// for( int i=0; i<result.size(); ++i )
	// cout << result[i] << " "; // Print the result to the terminal

	// Start field

	sdlAux = new SDL2Aux(SCREEN_WIDTH, SCREEN_HEIGHT);
	InitStars();
	t = SDL_GetTicks();
	while (!sdlAux->quitEvent()) {
		Update();
		DrawStarField();
		// Draw();
	}
	sdlAux->saveBMP("screenshot.bmp");
	return 0;
}

void Update()
{
	int t2 = SDL_GetTicks();
	float dt = float(t2-t);
	t = t2;

	float v = 0.00005f;

	for(int s=0; s<stars.size(); ++s )
	{
	stars[s].z -= v * dt;
	// Add code for update of stars
	if( stars[s].z <= 0 ) stars[s].z += 1;
	if( stars[s].z > 1 ) stars[s].z -= 1;
	}

}

void InitStars() {
    for (int i = 0; i < stars.size(); i++) {
        float x = 2.0f * (float(rand()) / float(RAND_MAX)) - 1;
        float y = 2.0f * (float(rand()) / float(RAND_MAX)) - 1;
        float z = (float(rand()) / float(RAND_MAX));
        stars[i] = vec3(x, y, z);
    }
}

void DrawStarField() {
    float f = SCREEN_HEIGHT / 2.0f;
    sdlAux->clearPixels();
    
    for (int i = 0; i < stars.size(); i++) {
        int u = (f * (stars[i].x / stars[i].z)) + (SCREEN_WIDTH / 2);
        int v = (f * (stars[i].y / stars[i].z)) + (SCREEN_HEIGHT / 2);
        // vec3 whiteColor(1, 1, 1);
		vec3 color = 0.2f * vec3(1,1,1) / (stars[i].z*stars[i].z);
        sdlAux->putPixel(u, v, color);
    }
    sdlAux->render();
}



void Draw()
{
	Interpolate( topLeft, bottomLeft, leftSide );
	Interpolate( topRight, bottomRight, rightSide );
	vector <vec3> horizenColor( SCREEN_WIDTH );
	sdlAux->clearPixels();

	for (int y = 0; y<SCREEN_HEIGHT; ++y)
	{
		Interpolate(leftSide[y], rightSide[y], horizenColor);
		for (int x = 0; x<SCREEN_WIDTH; ++x)
		{
			
			// cout << horizenColor[x] << " ";
			// vec3 color(0.1, 0.3, 0.4);
			sdlAux->putPixel(x, y, horizenColor[x]);
			// sdlAux->putPixel(x, y, color);
		}
	}

	sdlAux->render();
}

// version 2.2
void Interpolate (float a, float b, vector<float>& result) {
	float value = a;
	if (result.size() == 1){
		result[0] = value;
		return;
	}

	for (int i=0; i < result.size(); i++){
		result[i] = a + i * (((b-a)/(result.size()-1)));
	}

}


void Interpolate (vec3 a, vec3 b, vector<vec3>& result) {
	vec3 value = a;
	if (result.size() == 1){
		result[0] = value;
		return;
	}

	for (int i=0; i < result.size(); i++){
		result[i].x = a.x + i * (((b.x-a.x)/(result.size()-1)));
		result[i].y = a.y + i * (((b.y-a.y)/(result.size()-1)));
		result[i].z = a.z + i * (((b.z-a.z)/(result.size()-1)));
	}

}