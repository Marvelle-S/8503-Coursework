#include "TutorialGame.h"
#include "Quaternion.h"  // NCL::Maths::Quaternion

using namespace NCL;
using namespace CSC8503;

namespace MapData {
    void AddMapToWorld(TutorialGame* game) {
        // FLOOOR
        GameObject* obj_0 = game->AddCubeToWorld(Vector3(18.73328f, -4.0f, 47.5027f), Vector3(51.0f, 0.4999999f, 49.99999f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        // obj_0->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects
        GameObject* obj_1 = game->AddCubeToWorld(Vector3(13.0f, 0.0f, 74.6f), Vector3(1.0f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.7, 0.1, 0.1, 0.7)
        // Converted rotation: (0.700930, -0.093255, -0.093255, -0.700930)
        obj_1->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7009304f, -0.0932552f, -0.0932552f, -0.7009304f));

        // LevelObjects.001
        GameObject* obj_2 = game->AddCubeToWorld(Vector3(-1.0f, 0.0f, 47.6f), Vector3(2.094699f, 1.1f, 1.1f), 0.0f);
        // Unity rotation: (-0.6, -0.3, -0.3, 0.6)
        // Converted rotation: (-0.649184, -0.280287, -0.280287, 0.649184)
        obj_2->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6491836f, -0.2802867f, -0.2802867f, 0.6491836f));

        // LevelObjects.002
        GameObject* obj_3 = game->AddCubeToWorld(Vector3(47.0f, 0.0f, 62.6f), Vector3(3.618118f, 3.275389f, 3.177137f), 0.0f);
        // Unity rotation: (0.3, 0.6, 0.6, -0.3)
        // Converted rotation: (-0.316154, -0.647052, -0.627108, 0.296827)
        obj_3->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.3161539f, -0.6470518f, -0.6271079f, 0.2968271f));

        // LevelObjects.003
        GameObject* obj_4 = game->AddCubeToWorld(Vector3(41.0f, 0.0f, 39.6f), Vector3(4.888278f, 2.241055f, 1.3f), 0.0f);
        // Unity rotation: (-0.7, -0.1, -0.1, 0.7)
        // Converted rotation: (-0.693145, -0.086127, -0.090792, 0.709852)
        obj_4->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6931447f, -0.0861271f, -0.0907916f, 0.7098517f));

        // LevelObjects.004
        GameObject* obj_5 = game->AddCubeToWorld(Vector3(9.0f, 0.0f, 31.6f), Vector3(3.760215f, 1.584866f, 2.092334f), 0.0f);
        // Unity rotation: (-0.7, -0.1, -0.1, 0.7)
        // Converted rotation: (-0.698764, -0.108303, -0.108303, 0.698764)
        obj_5->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6987636f, -0.1083026f, -0.1083026f, 0.6987636f));

        // LevelObjects.005
        GameObject* obj_6 = game->AddCubeToWorld(Vector3(32.0f, 0.0f, 11.6f), Vector3(4.0f, 1.617406f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_6->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects.006
        GameObject* obj_7 = game->AddCubeToWorld(Vector3(65.0f, 0.0f, 44.6f), Vector3(2.0f, 2.0f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_7->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects.007
        GameObject* obj_8 = game->AddCubeToWorld(Vector3(12.0f, 0.0f, 71.6f), Vector3(1.5f, 1.5f, 1.5f), 0.0f);
        // Unity rotation: (-0.7, -0.1, -0.1, 0.7)
        // Converted rotation: (-0.693580, -0.137650, -0.137650, 0.693580)
        obj_8->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6935796f, -0.1376496f, -0.1376496f, 0.6935796f));

        // LevelObjects.008
        GameObject* obj_9 = game->AddCubeToWorld(Vector3(-8.533268f, 0.0f, 70.00949f), Vector3(1.0f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.4, 0.6, 0.6, 0.4)
        // Converted rotation: (0.412368, -0.574415, -0.574415, -0.412368)
        obj_9->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.4123675f, -0.5744154f, -0.5744154f, -0.4123675f));

        // LevelObjects.009
        GameObject* obj_10 = game->AddCubeToWorld(Vector3(-11.46673f, 0.0f, 71.19051f), Vector3(1.5f, 1.5f, 1.5f), 0.0f);
        // Unity rotation: (-0.6, 0.4, 0.4, 0.6)
        // Converted rotation: (0.575508, -0.410842, -0.410842, -0.575508)
        obj_10->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5755075f, -0.4108419f, -0.4108419f, -0.5755075f));

        // LevelObjects.010
        GameObject* obj_11 = game->AddCubeToWorld(Vector3(-11.0f, 0.0f, 76.6f), Vector3(2.4f, 2.4f, 2.4f), 0.0f);
        // Unity rotation: (-0.5, 0.5, 0.5, 0.5)
        // Converted rotation: (0.459675, -0.537307, -0.537307, -0.459675)
        obj_11->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.4596754f, -0.5373067f, -0.5373067f, -0.4596754f));

        // LevelObjects.011
        GameObject* obj_12 = game->AddCubeToWorld(Vector3(-12.0f, 0.0f, 91.6f), Vector3(1.0f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.7, 0.1, 0.1, 0.7)
        // Converted rotation: (0.700930, -0.093255, -0.093255, -0.700930)
        obj_12->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7009304f, -0.0932552f, -0.0932552f, -0.7009304f));

        // LevelObjects.012
        GameObject* obj_13 = game->AddCubeToWorld(Vector3(-26.0f, 0.0f, 74.6f), Vector3(1.904272f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.6, -0.3, -0.3, 0.6)
        // Converted rotation: (-0.649184, -0.280287, -0.280287, 0.649184)
        obj_13->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6491836f, -0.2802867f, -0.2802867f, 0.6491836f));

        // LevelObjects.013
        GameObject* obj_14 = game->AddCubeToWorld(Vector3(-26.0f, 0.0f, 78.6f), Vector3(1.904272f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.7, 0.1, 0.1, 0.7)
        // Converted rotation: (0.705077, -0.053538, -0.053538, -0.705077)
        obj_14->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7050771f, -0.0535378f, -0.0535378f, -0.7050771f));

        // LevelObjects.014
        GameObject* obj_15 = game->AddCubeToWorld(Vector3(63.0f, 0.0f, 77.6f), Vector3(1.904272f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (0.3, 0.6, 0.6, -0.3)
        // Converted rotation: (-0.282667, -0.648151, -0.648151, 0.282667)
        obj_15->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.2826669f, -0.6481508f, -0.6481508f, 0.2826669f));

        // LevelObjects.015
        GameObject* obj_16 = game->AddCubeToWorld(Vector3(46.0f, 0.0f, 19.6f), Vector3(1.904272f, 1.723888f, 1.672177f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_16->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects.016
        GameObject* obj_17 = game->AddCubeToWorld(Vector3(39.0f, 0.0f, 77.6f), Vector3(1.904273f, 1.723889f, 1.672178f), 0.0f);
        // Unity rotation: (-0.6, 0.4, 0.4, 0.6)
        // Converted rotation: (0.612372, -0.353553, -0.353553, -0.612372)
        obj_17->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.6123724f, -0.3535534f, -0.3535534f, -0.6123724f));

        // LevelObjects.017
        GameObject* obj_18 = game->AddCubeToWorld(Vector3(22.0f, 0.0f, 76.6f), Vector3(2.665981f, 2.413444f, 2.341048f), 0.0f);
        // Unity rotation: (-0.7, -0.2, -0.2, 0.7)
        // Converted rotation: (-0.674380, -0.212631, -0.212631, 0.674380)
        obj_18->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6743797f, -0.2126312f, -0.2126312f, 0.6743797f));

        // LevelObjects.018
        GameObject* obj_19 = game->AddCubeToWorld(Vector3(-2.0f, 0.0f, 24.6f), Vector3(1.904272f, 1.723888f, 1.672177f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_19->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects.019
        GameObject* obj_20 = game->AddCubeToWorld(Vector3(17.0f, 0.0f, 55.6f), Vector3(1.880107f, 4.300046f, 1.0f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.469004, -0.529183, -0.529183, 0.469004)
        obj_20->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.4690041f, -0.5291834f, -0.5291834f, 0.4690041f));

        // LevelObjects.020
        GameObject* obj_21 = game->AddCubeToWorld(Vector3(-17.0f, 0.0f, 53.6f), Vector3(3.760214f, 1.584866f, 2.092334f), 0.0f);
        // Unity rotation: (-0.6, 0.4, 0.4, 0.6)
        // Converted rotation: (0.611468, -0.355115, -0.355115, -0.611468)
        obj_21->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.6114679f, -0.3551154f, -0.3551154f, -0.6114679f));

        // LevelObjects.021
        GameObject* obj_22 = game->AddCubeToWorld(Vector3(47.0f, 0.0f, 77.6f), Vector3(2.0f, 2.0f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_22->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects.022
        GameObject* obj_23 = game->AddCubeToWorld(Vector3(-25.0f, 0.0f, 39.6f), Vector3(2.0f, 2.0f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_23->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelObjects.023
        GameObject* obj_24 = game->AddCubeToWorld(Vector3(-15.0f, 0.0f, 22.6f), Vector3(1.904272f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.6, -0.3, -0.3, 0.6)
        // Converted rotation: (-0.649184, -0.280287, -0.280287, 0.649184)
        obj_24->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6491836f, -0.2802867f, -0.2802867f, 0.6491836f));

        // LevelObjects.024
        GameObject* obj_25 = game->AddCubeToWorld(Vector3(-15.0f, 0.0f, 26.6f), Vector3(1.904272f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.7, 0.1, 0.1, 0.7)
        // Converted rotation: (0.705077, -0.053538, -0.053538, -0.705077)
        obj_25->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7050771f, -0.0535378f, -0.0535378f, -0.7050771f));

        // LevelObjects.025
        GameObject* obj_26 = game->AddCubeToWorld(Vector3(25.22788f, -0.0726024f, 26.02296f), Vector3(1.904272f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.5, -0.5, -0.5, 0.5)
        // Converted rotation: (-0.535666, -0.476961, -0.474746, 0.510086)
        obj_26->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5356655f, -0.4769609f, -0.4747455f, 0.5100858f));

        // LevelObjects.026
        GameObject* obj_27 = game->AddCubeToWorld(Vector3(22.77212f, 0.0726024f, 29.17704f), Vector3(1.904273f, 1.0f, 1.0f), 0.0f);
        // Unity rotation: (-0.7, -0.2, -0.2, 0.7)
        // Converted rotation: (-0.695969, -0.173365, -0.183290, 0.672293)
        obj_27->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.6959685f, -0.1733648f, -0.1832895f, 0.6722927f));

        // LevelWalls
        GameObject* obj_28 = game->AddCubeToWorld(Vector3(2.23328f, 0.0f, 94.6064f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_28->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.001
        GameObject* obj_29 = game->AddCubeToWorld(Vector3(-2.76672f, 0.0f, 94.6064f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_29->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.002
        GameObject* obj_30 = game->AddCubeToWorld(Vector3(-9.466721f, 0.0f, 94.6064f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_30->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.003
        GameObject* obj_31 = game->AddCubeToWorld(Vector3(9.033279f, 0.0f, 94.6064f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_31->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.004
        GameObject* obj_32 = game->AddCubeToWorld(Vector3(-16.26672f, 0.0f, 94.6064f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_32->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.005
        GameObject* obj_33 = game->AddCubeToWorld(Vector3(15.73328f, 0.0f, 94.6064f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_33->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.006
        GameObject* obj_34 = game->AddCubeToWorld(Vector3(15.73328f, 0.0f, 88.3527f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_34->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.007
        GameObject* obj_35 = game->AddCubeToWorld(Vector3(15.73328f, 0.0f, 81.6527f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_35->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.008
        GameObject* obj_36 = game->AddCubeToWorld(Vector3(21.88328f, 0.0f, 81.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_36->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.009
        GameObject* obj_37 = game->AddCubeToWorld(Vector3(28.58328f, 0.0f, 81.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_37->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.010
        GameObject* obj_38 = game->AddCubeToWorld(Vector3(34.88328f, 0.0f, 81.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_38->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.011
        GameObject* obj_39 = game->AddCubeToWorld(Vector3(41.58327f, 0.0f, 81.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_39->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.012
        GameObject* obj_40 = game->AddCubeToWorld(Vector3(47.88327f, 0.0f, 81.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_40->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.013
        GameObject* obj_41 = game->AddCubeToWorld(Vector3(54.58327f, 0.0f, 81.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_41->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.014
        GameObject* obj_42 = game->AddCubeToWorld(Vector3(-16.26672f, 0.0f, 88.4027f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_42->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.015
        GameObject* obj_43 = game->AddCubeToWorld(Vector3(-16.26672f, 0.0f, 81.6027f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_43->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.016
        GameObject* obj_44 = game->AddCubeToWorld(Vector3(-22.86672f, 0.0f, 81.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_44->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.017
        GameObject* obj_45 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 81.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_45->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.018
        GameObject* obj_46 = game->AddCubeToWorld(Vector3(60.93328f, 0.0f, 81.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_46->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.019
        GameObject* obj_47 = game->AddCubeToWorld(Vector3(67.63328f, 0.0f, 81.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_47->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.020
        GameObject* obj_48 = game->AddCubeToWorld(Vector3(67.73328f, 0.0f, 69.1527f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_48->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.021
        GameObject* obj_49 = game->AddCubeToWorld(Vector3(67.73328f, 0.0f, 56.7027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_49->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.022
        GameObject* obj_50 = game->AddCubeToWorld(Vector3(67.73328f, 0.0f, 44.2277f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_50->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.023
        GameObject* obj_51 = game->AddCubeToWorld(Vector3(67.73328f, 0.0f, 31.77771f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_51->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.024
        GameObject* obj_52 = game->AddCubeToWorld(Vector3(67.73328f, 0.0f, 19.52769f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_52->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.025
        GameObject* obj_53 = game->AddCubeToWorld(Vector3(67.73328f, 0.0f, 7.077698f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_53->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.026
        GameObject* obj_54 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 56.7027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_54->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.027
        GameObject* obj_55 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 44.2277f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_55->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.028
        GameObject* obj_56 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 31.77771f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_56->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.029
        GameObject* obj_57 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 19.52769f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_57->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.030
        GameObject* obj_58 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 7.077698f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_58->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.031
        GameObject* obj_59 = game->AddCubeToWorld(Vector3(-29.66672f, 0.0f, 69.0527f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_59->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.032
        GameObject* obj_60 = game->AddCubeToWorld(Vector3(18.08828f, 0.0f, 7.002701f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_60->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.033
        GameObject* obj_61 = game->AddCubeToWorld(Vector3(30.56328f, 0.0f, 7.002701f), Vector3(11.6f, 0.6000002f, 4.025138f), 0.0f);
        // Unity rotation: (0.0, 0.7, 0.7, 0.0)
        // Converted rotation: (0.000000, -0.707107, -0.707107, 0.000000)
        obj_61->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.0f, -0.7071068f, -0.7071068f, 0.0f));

        // LevelWalls.034
        GameObject* obj_62 = game->AddCubeToWorld(Vector3(43.01328f, 0.0f, 7.002701f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_62->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.035
        GameObject* obj_63 = game->AddCubeToWorld(Vector3(55.26328f, 0.0f, 7.002701f), Vector3(11.6f, 0.6000002f, 4.025138f), 0.0f);
        // Unity rotation: (0.0, 0.7, 0.7, 0.0)
        // Converted rotation: (0.000000, -0.707107, -0.707107, 0.000000)
        obj_63->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.0f, -0.7071068f, -0.7071068f, 0.0f));

        // LevelWalls.036
        GameObject* obj_64 = game->AddCubeToWorld(Vector3(5.738281f, 0.0f, 7.002701f), Vector3(11.6f, 0.6000002f, 4.025138f), 0.0f);
        // Unity rotation: (0.0, 0.7, 0.7, 0.0)
        // Converted rotation: (0.000000, -0.707107, -0.707107, 0.000000)
        obj_64->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.0f, -0.7071068f, -0.7071068f, 0.0f));

        // LevelWalls.037
        GameObject* obj_65 = game->AddCubeToWorld(Vector3(-6.591719f, 0.0f, 7.002701f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_65->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.038
        GameObject* obj_66 = game->AddCubeToWorld(Vector3(-18.11672f, 0.0f, 7.002701f), Vector3(11.136f, 0.6000002f, 4.025138f), 0.0f);
        // Unity rotation: (0.0, 0.7, 0.7, 0.0)
        // Converted rotation: (0.000000, -0.707107, -0.707107, 0.000000)
        obj_66->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.0f, -0.7071068f, -0.7071068f, 0.0f));

        // LevelWalls.039
        GameObject* obj_67 = game->AddCubeToWorld(Vector3(15.73328f, 0.0f, 75.0527f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_67->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.040
        GameObject* obj_68 = game->AddCubeToWorld(Vector3(15.73328f, 0.0f, 68.3527f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_68->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.041
        GameObject* obj_69 = game->AddCubeToWorld(Vector3(-16.26672f, 0.0f, 75.1027f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_69->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.042
        GameObject* obj_70 = game->AddCubeToWorld(Vector3(-16.26672f, 0.0f, 68.3027f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_70->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.043
        GameObject* obj_71 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 68.0027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_71->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.044
        GameObject* obj_72 = game->AddCubeToWorld(Vector3(-4.26672f, 0.0f, 68.0027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_72->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.045
        GameObject* obj_73 = game->AddCubeToWorld(Vector3(-9.466721f, 0.0f, 68.0027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_73->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.046
        GameObject* obj_74 = game->AddCubeToWorld(Vector3(9.033279f, 0.0f, 68.0027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_74->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.047
        GameObject* obj_75 = game->AddCubeToWorld(Vector3(-0.2667198f, 0.0f, 94.6064f), Vector3(1.74f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_75->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.048
        GameObject* obj_76 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 61.8527f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_76->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.049
        GameObject* obj_77 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 55.1527f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_77->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.050
        GameObject* obj_78 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 48.8527f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_78->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.051
        GameObject* obj_79 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 42.1527f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_79->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.052
        GameObject* obj_80 = game->AddCubeToWorld(Vector3(-1.916721f, 0.0f, 42.0027f), Vector3(5.8f, 0.6000002f, 4.025138f), 0.0f);
        // Unity rotation: (0.0, 0.7, 0.7, 0.0)
        // Converted rotation: (0.000000, -0.707107, -0.707107, 0.000000)
        obj_80->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.0f, -0.7071068f, -0.7071068f, 0.0f));

        // LevelWalls.053
        GameObject* obj_81 = game->AddCubeToWorld(Vector3(-8.616718f, 0.0f, 42.0027f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.0, 0.7, 0.7, 0.0)
        // Converted rotation: (0.000000, -0.707107, -0.707107, 0.000000)
        obj_81->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.0f, -0.7071068f, -0.7071068f, 0.0f));

        // LevelWalls.054
        GameObject* obj_82 = game->AddCubeToWorld(Vector3(-24.11672f, 0.0f, 42.0027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_82->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0000001f, 0.0000001f, -0.7072288f));

        // LevelWalls.055
        GameObject* obj_83 = game->AddCubeToWorld(Vector3(-17.41672f, 0.0f, 42.0027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_83->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0000001f, 0.0000001f, -0.7072288f));

        // LevelWalls.056
        GameObject* obj_84 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 12.65271f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_84->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.057
        GameObject* obj_85 = game->AddCubeToWorld(Vector3(4.23328f, 0.0f, 19.3527f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_85->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.058
        GameObject* obj_86 = game->AddCubeToWorld(Vector3(-10.26672f, 0.0f, 25.65271f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_86->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.059
        GameObject* obj_87 = game->AddCubeToWorld(Vector3(-10.26672f, 0.0f, 32.3527f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_87->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.060
        GameObject* obj_88 = game->AddCubeToWorld(Vector3(-17.11672f, 0.0f, 19.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_88->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.061
        GameObject* obj_89 = game->AddCubeToWorld(Vector3(-10.41672f, 0.0f, 19.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_89->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.062
        GameObject* obj_90 = game->AddCubeToWorld(Vector3(10.38328f, 0.0f, 42.1527f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_90->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.063
        GameObject* obj_91 = game->AddCubeToWorld(Vector3(17.08328f, 0.0f, 42.1527f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_91->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.064
        GameObject* obj_92 = game->AddCubeToWorld(Vector3(10.38328f, 0.0f, 19.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_92->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.065
        GameObject* obj_93 = game->AddCubeToWorld(Vector3(17.08328f, 0.0f, 19.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_93->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.066
        GameObject* obj_94 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 26.2027f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_94->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.067
        GameObject* obj_95 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 19.5027f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_95->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.068
        GameObject* obj_96 = game->AddCubeToWorld(Vector3(21.60328f, 0.0f, 32.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_96->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.069
        GameObject* obj_97 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 32.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_97->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.070
        GameObject* obj_98 = game->AddCubeToWorld(Vector3(34.95327f, 0.0f, 32.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_98->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.071
        GameObject* obj_99 = game->AddCubeToWorld(Vector3(41.65327f, 0.0f, 32.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_99->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.072
        GameObject* obj_100 = game->AddCubeToWorld(Vector3(47.95327f, 0.0f, 32.5027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_100->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.073
        GameObject* obj_101 = game->AddCubeToWorld(Vector3(54.65327f, 0.0f, 32.5027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_101->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.074
        GameObject* obj_102 = game->AddCubeToWorld(Vector3(54.80328f, 0.0f, 26.2027f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_102->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.075
        GameObject* obj_103 = game->AddCubeToWorld(Vector3(54.80328f, 0.0f, 19.5027f), Vector3(1.0f, 1.0f, 5.750198f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_103->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.076
        GameObject* obj_104 = game->AddCubeToWorld(Vector3(41.63328f, 0.0f, 69.1527f), Vector3(11.6f, 0.6000004f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, 0.5, 0.5, -0.5)
        // Converted rotation: (-0.500000, -0.500000, -0.500000, 0.500000)
        obj_104->GetTransform().SetOrientation(NCL::Maths::Quaternion(-0.5f, -0.5f, -0.5f, 0.5f));

        // LevelWalls.077
        GameObject* obj_105 = game->AddCubeToWorld(Vector3(41.63328f, 0.0f, 56.7027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_105->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.078
        GameObject* obj_106 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 38.8527f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_106->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.079
        GameObject* obj_107 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 45.1527f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_107->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.080
        GameObject* obj_108 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 51.3527f), Vector3(5.8f, 0.6000003f, 4.025138f), 0.0f);
        // Unity rotation: (0.5, -0.5, -0.5, -0.5)
        // Converted rotation: (0.500000, -0.500000, -0.500000, -0.500000)
        obj_108->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.5f, -0.5f, -0.5f, -0.5f));

        // LevelWalls.081
        GameObject* obj_109 = game->AddCubeToWorld(Vector3(28.30328f, 0.0f, 57.6527f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_109->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.082
        GameObject* obj_110 = game->AddCubeToWorld(Vector3(47.88327f, 0.0f, 56.7027f), Vector3(5.8f, 0.5999998f, 4.025137f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_110->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // LevelWalls.083
        GameObject* obj_111 = game->AddCubeToWorld(Vector3(54.58327f, 0.0f, 56.7027f), Vector3(1.0f, 0.9999998f, 5.750197f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_111->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // Platform
        GameObject* obj_112 = game->AddCubeToWorld(Vector3(-0.2667198f, 0.0f, 81.46705f), Vector3(2.5f, 2.5f, 0.4999999f), 0.0f);
        // Unity rotation: (-0.7, 0.0, 0.0, 0.7)
        // Converted rotation: (0.706985, 0.000000, 0.000000, -0.707229)
        obj_112->GetTransform().SetOrientation(NCL::Maths::Quaternion(0.7069847f, 0.0f, 0.0f, -0.7072288f));

        // ProjectLevel
        GameObject* obj_113 = game->AddCubeToWorld(Vector3(0.0f, 0.0f, 71.6f), Vector3(0.5f, 0.5f, 0.5f), 0.0f);
        // No rotation needed

    }
}
