#include "AddShapeInVertArr.hpp"
#include"constants.hpp"

void add::regularPoligon(VertexArray& Va, ParamShape& param)
{
	param.angle *= constants::toRadian;

	Va.addIndexVertex({param.pos , param.color});

	size_t nullPoint = Va.vertices.size() - 1;

	for (unsigned int i = 0; i < param.poligon; i++) {
		float angle = (float(i) / param.poligon * constants::P2) + param.angle;

		sf::Vector2f pos = param.pos + 
			(sf::Vector2f(cosf(angle), sinf(angle)) * param.radius);

		if (i >= 2) {
			Va.addIndex(nullPoint);
			Va.addIndex(Va.vertices.size()-1);
		}

		Va.addIndexVertex({ pos , param.color });
	}
	Va.addIndex(nullPoint);
	Va.addIndex(Va.vertices.size() - 1);
	Va.addIndex(nullPoint + 1);

}


