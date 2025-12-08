#include "TutorialGame.h"
#include "Quaternion.h"  // NCL::Maths::Quaternion

using namespace NCL;
using namespace CSC8503;

namespace MapData {
    void AddMapToWorld(TutorialGame* game) {
        // FLOOOR
        GameObject* obj_0 = game->AddCubeToWorld(Vector3(14.46217f, -1.35f, 18.24137f), Vector3(53.55f, 0.35f, 52.5f), 0.0f);
        // No rotation needed

        // LevelObjects
        GameObject* obj_1 = game->AddCubeToWorld(Vector3(8.442227f, 0.0f, -10.21079f), Vector3(1.288009f, 0.7f, 1.288009f), 0.0f);
        // No rotation needed

        // LevelObjects.001
        GameObject* obj_2 = game->AddCubeToWorld(Vector3(-6.257773f, 0.0f, 18.13921f), Vector3(2.348922f, 0.77f, 2.392865f), 0.0f);
        // No rotation needed

        // LevelObjects.002
        GameObject* obj_3 = game->AddCubeToWorld(Vector3(44.14223f, 0.0f, 2.389207f), Vector3(5.082308f, 2.321573f, 5.185583f), 0.0f);
        // No rotation needed

        // LevelObjects.003
        GameObject* obj_4 = game->AddCubeToWorld(Vector3(37.84223f, 0.0f, 26.53921f), Vector3(5.561088f, 0.9777129f, 3.585541f), 0.0f);
        // No rotation needed

        // LevelObjects.004
        GameObject* obj_5 = game->AddCubeToWorld(Vector3(4.242227f, 0.0f, 34.93921f), Vector3(4.266727f, 1.464633f, 2.781206f), 0.0f);
        // No rotation needed

        // LevelObjects.005
        GameObject* obj_6 = game->AddCubeToWorld(Vector3(28.39223f, 0.0f, 55.9392f), Vector3(4.2f, 4.025138f, 1.698277f), 0.0f);
        // No rotation needed

        // LevelObjects.006
        GameObject* obj_7 = game->AddCubeToWorld(Vector3(63.04222f, 0.0f, 21.28921f), Vector3(2.1f, 4.025138f, 2.1f), 0.0f);
        // No rotation needed

        // LevelObjects.007
        GameObject* obj_8 = game->AddCubeToWorld(Vector3(7.392228f, 0.0f, -7.060793f), Vector3(2.057098f, 1.05f, 2.057098f), 0.0f);
        // No rotation needed

        // LevelObjects.008
        GameObject* obj_9 = game->AddCubeToWorld(Vector3(-14.1677f, 0.0f, -5.390761f), Vector3(1.330658f, 0.7f, 1.330658f), 0.0f);
        // No rotation needed

        // LevelObjects.009
        GameObject* obj_10 = game->AddCubeToWorld(Vector3(-17.24784f, 0.0f, -6.630825f), Vector3(2.001205f, 1.05f, 2.001205f), 0.0f);
        // No rotation needed

        // LevelObjects.010
        GameObject* obj_11 = game->AddCubeToWorld(Vector3(-16.75777f, 0.0f, -12.31079f), Vector3(2.879706f, 1.68f, 2.879706f), 0.0f);
        // No rotation needed

        // LevelObjects.011
        GameObject* obj_12 = game->AddCubeToWorld(Vector3(-17.80777f, 0.0f, -28.06079f), Vector3(1.288009f, 0.7f, 1.288009f), 0.0f);
        // No rotation needed

        // LevelObjects.012
        GameObject* obj_13 = game->AddCubeToWorld(Vector3(-32.50777f, 0.0f, -10.21079f), Vector3(2.135384f, 0.7f, 2.175332f), 0.0f);
        // No rotation needed

        // LevelObjects.013
        GameObject* obj_14 = game->AddCubeToWorld(Vector3(-32.50777f, 0.0f, -14.41079f), Vector3(2.135104f, 0.7f, 1.33987f), 0.0f);
        // No rotation needed

        // LevelObjects.014
        GameObject* obj_15 = game->AddCubeToWorld(Vector3(60.94223f, 0.0f, -13.36079f), Vector3(2.129931f, 0.7f, 2.179727f), 0.0f);
        // No rotation needed

        // LevelObjects.015
        GameObject* obj_16 = game->AddCubeToWorld(Vector3(43.09222f, 0.0f, 47.5392f), Vector3(1.999486f, 1.170524f, 1.810083f), 0.0f);
        // No rotation needed

        // LevelObjects.016
        GameObject* obj_17 = game->AddCubeToWorld(Vector3(35.74223f, 0.0f, -13.36079f), Vector3(2.567321f, 1.170524f, 2.636647f), 0.0f);
        // No rotation needed

        // LevelObjects.017
        GameObject* obj_18 = game->AddCubeToWorld(Vector3(17.89223f, 0.0f, -12.31079f), Vector3(3.746546f, 1.638734f, 3.681428f), 0.0f);
        // No rotation needed

        // LevelObjects.018
        GameObject* obj_19 = game->AddCubeToWorld(Vector3(-7.307771f, 0.0f, 42.2892f), Vector3(1.999486f, 1.170524f, 1.810083f), 0.0f);
        // No rotation needed

        // LevelObjects.019
        GameObject* obj_20 = game->AddCubeToWorld(Vector3(12.64223f, 0.0f, 9.739207f), Vector3(4.719516f, 0.7f, 2.502253f), 0.0f);
        // No rotation needed

        // LevelObjects.020
        GameObject* obj_21 = game->AddCubeToWorld(Vector3(-23.05777f, 0.0f, 11.83921f), Vector3(3.40202f, 1.464633f, 4.253983f), 0.0f);
        // No rotation needed

        // LevelObjects.021
        GameObject* obj_22 = game->AddCubeToWorld(Vector3(44.14223f, 0.0f, -13.36079f), Vector3(2.1f, 4.025138f, 2.1f), 0.0f);
        // No rotation needed

        // LevelObjects.022
        GameObject* obj_23 = game->AddCubeToWorld(Vector3(-31.45777f, 0.0f, 26.53921f), Vector3(2.1f, 4.025138f, 2.1f), 0.0f);
        // No rotation needed

        // LevelObjects.023
        GameObject* obj_24 = game->AddCubeToWorld(Vector3(-20.95777f, 0.0f, 44.3892f), Vector3(2.135384f, 0.7f, 2.175332f), 0.0f);
        // No rotation needed

        // LevelObjects.024
        GameObject* obj_25 = game->AddCubeToWorld(Vector3(-20.95777f, 0.0f, 40.18921f), Vector3(2.135104f, 0.7f, 1.33987f), 0.0f);
        // No rotation needed

        // LevelObjects.025
        GameObject* obj_26 = game->AddCubeToWorld(Vector3(21.2815f, -0.0508217f, 40.79509f), Vector3(1.256648f, 0.7523248f, 2.118452f), 0.0f);
        // No rotation needed

        // LevelObjects.026
        GameObject* obj_27 = game->AddCubeToWorld(Vector3(18.70295f, 0.0508217f, 37.48332f), Vector3(2.280226f, 0.7315412f, 1.92236f), 0.0f);
        // No rotation needed

        // LevelWalls
        GameObject* obj_28 = game->AddCubeToWorld(Vector3(-2.862828f, 0.0f, -31.21751f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.001
        GameObject* obj_29 = game->AddCubeToWorld(Vector3(-8.112827f, 0.0f, -31.21751f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.002
        GameObject* obj_30 = game->AddCubeToWorld(Vector3(-15.14783f, 0.0f, -31.21751f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.003
        GameObject* obj_31 = game->AddCubeToWorld(Vector3(4.277171f, 0.0f, -31.21751f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.004
        GameObject* obj_32 = game->AddCubeToWorld(Vector3(-22.28783f, 0.0f, -31.21751f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.005
        GameObject* obj_33 = game->AddCubeToWorld(Vector3(11.31217f, 0.0f, -31.21751f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.006
        GameObject* obj_34 = game->AddCubeToWorld(Vector3(11.31217f, 0.0f, -24.65113f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.007
        GameObject* obj_35 = game->AddCubeToWorld(Vector3(11.31217f, 0.0f, -17.61613f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.008
        GameObject* obj_36 = game->AddCubeToWorld(Vector3(17.76967f, 0.0f, -17.45863f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.009
        GameObject* obj_37 = game->AddCubeToWorld(Vector3(24.80467f, 0.0f, -17.45863f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.010
        GameObject* obj_38 = game->AddCubeToWorld(Vector3(31.41967f, 0.0f, -17.45863f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.011
        GameObject* obj_39 = game->AddCubeToWorld(Vector3(38.45467f, 0.0f, -17.45863f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.012
        GameObject* obj_40 = game->AddCubeToWorld(Vector3(45.06967f, 0.0f, -17.45863f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.013
        GameObject* obj_41 = game->AddCubeToWorld(Vector3(52.10467f, 0.0f, -17.45863f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.014
        GameObject* obj_42 = game->AddCubeToWorld(Vector3(-22.28783f, 0.0f, -24.70363f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.015
        GameObject* obj_43 = game->AddCubeToWorld(Vector3(-22.28783f, 0.0f, -17.56363f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.016
        GameObject* obj_44 = game->AddCubeToWorld(Vector3(-29.21783f, 0.0f, -17.45863f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.017
        GameObject* obj_45 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, -17.45863f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.018
        GameObject* obj_46 = game->AddCubeToWorld(Vector3(58.77217f, 0.0f, -17.45863f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.019
        GameObject* obj_47 = game->AddCubeToWorld(Vector3(65.80717f, 0.0f, -17.45863f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.020
        GameObject* obj_48 = game->AddCubeToWorld(Vector3(65.91217f, 0.0f, -4.491132f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.021
        GameObject* obj_49 = game->AddCubeToWorld(Vector3(65.91217f, 0.0f, 8.581372f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.022
        GameObject* obj_50 = game->AddCubeToWorld(Vector3(65.91217f, 0.0f, 21.68012f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.023
        GameObject* obj_51 = game->AddCubeToWorld(Vector3(65.91217f, 0.0f, 34.75262f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.024
        GameObject* obj_52 = game->AddCubeToWorld(Vector3(65.91217f, 0.0f, 47.61513f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.025
        GameObject* obj_53 = game->AddCubeToWorld(Vector3(65.91217f, 0.0f, 60.68763f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.026
        GameObject* obj_54 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, 8.581372f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.027
        GameObject* obj_55 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, 21.68012f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.028
        GameObject* obj_56 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, 34.75262f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.029
        GameObject* obj_57 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, 47.61513f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.030
        GameObject* obj_58 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, 60.68763f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.031
        GameObject* obj_59 = game->AddCubeToWorld(Vector3(-36.35782f, 0.0f, -4.38613f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.032
        GameObject* obj_60 = game->AddCubeToWorld(Vector3(13.78492f, 0.0f, 60.76637f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.033
        GameObject* obj_61 = game->AddCubeToWorld(Vector3(26.88367f, 0.0f, 60.76637f), Vector3(12.18f, 2.817597f, 0.6300018f), 0.0f);
        // No rotation needed

        // LevelWalls.034
        GameObject* obj_62 = game->AddCubeToWorld(Vector3(39.95617f, 0.0f, 60.76637f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.035
        GameObject* obj_63 = game->AddCubeToWorld(Vector3(52.81868f, 0.0f, 60.76637f), Vector3(12.18f, 2.817597f, 0.6300018f), 0.0f);
        // No rotation needed

        // LevelWalls.036
        GameObject* obj_64 = game->AddCubeToWorld(Vector3(0.8174226f, 0.0f, 60.76637f), Vector3(12.18f, 2.817597f, 0.6300018f), 0.0f);
        // No rotation needed

        // LevelWalls.037
        GameObject* obj_65 = game->AddCubeToWorld(Vector3(-12.12908f, 0.0f, 60.76637f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.038
        GameObject* obj_66 = game->AddCubeToWorld(Vector3(-24.23033f, 0.0f, 60.76637f), Vector3(11.6928f, 2.817597f, 0.6300017f), 0.0f);
        // No rotation needed

        // LevelWalls.039
        GameObject* obj_67 = game->AddCubeToWorld(Vector3(11.31217f, 0.0f, -10.68613f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.040
        GameObject* obj_68 = game->AddCubeToWorld(Vector3(11.31217f, 0.0f, -3.651129f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.041
        GameObject* obj_69 = game->AddCubeToWorld(Vector3(-22.28783f, 0.0f, -10.73863f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.042
        GameObject* obj_70 = game->AddCubeToWorld(Vector3(-22.28783f, 0.0f, -3.59863f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.043
        GameObject* obj_71 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, -3.283631f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.044
        GameObject* obj_72 = game->AddCubeToWorld(Vector3(-9.687827f, 0.0f, -3.283631f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.045
        GameObject* obj_73 = game->AddCubeToWorld(Vector3(-15.14783f, 0.0f, -3.283631f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.046
        GameObject* obj_74 = game->AddCubeToWorld(Vector3(4.277171f, 0.0f, -3.283631f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.047
        GameObject* obj_75 = game->AddCubeToWorld(Vector3(-5.487828f, 0.0f, -31.21751f), Vector3(1.827f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.048
        GameObject* obj_76 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, 3.173871f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.049
        GameObject* obj_77 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, 10.20887f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.050
        GameObject* obj_78 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, 16.82387f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.051
        GameObject* obj_79 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, 23.85887f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.052
        GameObject* obj_80 = game->AddCubeToWorld(Vector3(-7.220329f, 0.0f, 24.01637f), Vector3(6.09f, 2.817597f, 0.6300009f), 0.0f);
        // No rotation needed

        // LevelWalls.053
        GameObject* obj_81 = game->AddCubeToWorld(Vector3(-14.25533f, 0.0f, 24.01637f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.054
        GameObject* obj_82 = game->AddCubeToWorld(Vector3(-30.53033f, 0.0f, 24.01637f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.055
        GameObject* obj_83 = game->AddCubeToWorld(Vector3(-23.49533f, 0.0f, 24.01637f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.056
        GameObject* obj_84 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, 54.83386f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.057
        GameObject* obj_85 = game->AddCubeToWorld(Vector3(-0.7628285f, 0.0f, 47.79887f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.058
        GameObject* obj_86 = game->AddCubeToWorld(Vector3(-15.98783f, 0.0f, 41.18386f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.059
        GameObject* obj_87 = game->AddCubeToWorld(Vector3(-15.98783f, 0.0f, 34.14887f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.060
        GameObject* obj_88 = game->AddCubeToWorld(Vector3(-23.18033f, 0.0f, 47.64137f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.061
        GameObject* obj_89 = game->AddCubeToWorld(Vector3(-16.14533f, 0.0f, 47.64137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.062
        GameObject* obj_90 = game->AddCubeToWorld(Vector3(5.694674f, 0.0f, 23.85887f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.063
        GameObject* obj_91 = game->AddCubeToWorld(Vector3(12.72967f, 0.0f, 23.85887f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.064
        GameObject* obj_92 = game->AddCubeToWorld(Vector3(5.694674f, 0.0f, 47.64137f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.065
        GameObject* obj_93 = game->AddCubeToWorld(Vector3(12.72967f, 0.0f, 47.64137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.066
        GameObject* obj_94 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 40.60637f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.067
        GameObject* obj_95 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 47.64137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.068
        GameObject* obj_96 = game->AddCubeToWorld(Vector3(17.47567f, 0.0f, 33.99137f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.069
        GameObject* obj_97 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 33.99137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.070
        GameObject* obj_98 = game->AddCubeToWorld(Vector3(31.49317f, 0.0f, 33.99137f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.071
        GameObject* obj_99 = game->AddCubeToWorld(Vector3(38.52816f, 0.0f, 33.99137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.072
        GameObject* obj_100 = game->AddCubeToWorld(Vector3(45.14317f, 0.0f, 33.99137f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.073
        GameObject* obj_101 = game->AddCubeToWorld(Vector3(52.17816f, 0.0f, 33.99137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.074
        GameObject* obj_102 = game->AddCubeToWorld(Vector3(52.33567f, 0.0f, 40.60637f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.075
        GameObject* obj_103 = game->AddCubeToWorld(Vector3(52.33567f, 0.0f, 47.64137f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.076
        GameObject* obj_104 = game->AddCubeToWorld(Vector3(38.50717f, 0.0f, -4.491132f), Vector3(0.6300009f, 2.817597f, 12.18f), 0.0f);
        // No rotation needed

        // LevelWalls.077
        GameObject* obj_105 = game->AddCubeToWorld(Vector3(38.50717f, 0.0f, 8.581372f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.078
        GameObject* obj_106 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 27.32387f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.079
        GameObject* obj_107 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 20.70887f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.080
        GameObject* obj_108 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 14.19887f), Vector3(0.6300004f, 2.817597f, 6.09f), 0.0f);
        // No rotation needed

        // LevelWalls.081
        GameObject* obj_109 = game->AddCubeToWorld(Vector3(24.51067f, 0.0f, 7.583868f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // LevelWalls.082
        GameObject* obj_110 = game->AddCubeToWorld(Vector3(45.06967f, 0.0f, 8.581372f), Vector3(6.09f, 2.817597f, 0.63f), 0.0f);
        // No rotation needed

        // LevelWalls.083
        GameObject* obj_111 = game->AddCubeToWorld(Vector3(52.10467f, 0.0f, 8.581372f), Vector3(1.05f, 4.025138f, 1.05f), 0.0f);
        // No rotation needed

        // Platform
        GameObject* obj_112 = game->AddCubeToWorld(Vector3(-5.487828f, 0.0f, -17.4212f), Vector3(2.625f, 0.35f, 2.625f), 0.0f);
        // No rotation needed

        // ProjectLevel
        GameObject* obj_113 = game->AddCubeToWorld(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.5f, 0.5f, 0.5f), 0.0f);
        // No rotation needed

    }
}
