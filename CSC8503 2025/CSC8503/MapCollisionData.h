#include "TutorialGame.h"
#include "Quaternion.h"  // NCL::Maths::Quaternion

using namespace NCL;
using namespace CSC8503;

namespace MapData {
    void AddMapToWorld(TutorialGame* game) {
        // FLOOOR
        GameObject* obj_0 = game->AddCubeToWorld(Vector3(13.1133f, -0.35f, 16.86811f), Vector3(35.7f, 0.35f, 35.0f), 0.0f);
        // No rotation needed

        // LevelObjects
        GameObject* obj_1 = game->AddCubeToWorld(Vector3(9.099999f, 0.0f, -2.1f), Vector3(0.8586729f, 0.7f, 0.8586729f), 0.0f);
        // No rotation needed

        // LevelObjects.001
        GameObject* obj_2 = game->AddCubeToWorld(Vector3(-0.7f, 0.0f, 16.8f), Vector3(1.565948f, 0.77f, 1.595243f), 0.0f);
        // No rotation needed

        // LevelObjects.002
        GameObject* obj_3 = game->AddCubeToWorld(Vector3(32.9f, 0.0f, 6.3f), Vector3(3.388205f, 2.321573f, 3.457055f), 0.0f);
        // No rotation needed

        // LevelObjects.003
        GameObject* obj_4 = game->AddCubeToWorld(Vector3(28.7f, 0.0f, 22.4f), Vector3(3.707392f, 0.9777129f, 2.390361f), 0.0f);
        // No rotation needed

        // LevelObjects.004
        GameObject* obj_5 = game->AddCubeToWorld(Vector3(6.3f, 0.0f, 28.0f), Vector3(2.844485f, 1.464633f, 1.854137f), 0.0f);
        // No rotation needed

        // LevelObjects.005
        GameObject* obj_6 = game->AddCubeToWorld(Vector3(22.4f, 0.0f, 42.0f), Vector3(2.8f, 4.025138f, 1.132185f), 0.0f);
        // No rotation needed

        // LevelObjects.006
        GameObject* obj_7 = game->AddCubeToWorld(Vector3(45.5f, 0.0f, 18.9f), Vector3(1.4f, 4.025138f, 1.4f), 0.0f);
        // No rotation needed

        // LevelObjects.007
        GameObject* obj_8 = game->AddCubeToWorld(Vector3(8.4f, 0.0f, 0.0f), Vector3(1.371399f, 1.05f, 1.371399f), 0.0f);
        // No rotation needed

        // LevelObjects.008
        GameObject* obj_9 = game->AddCubeToWorld(Vector3(-5.973287f, 0.0f, 1.113354f), Vector3(0.8871052f, 0.7f, 0.8871052f), 0.0f);
        // No rotation needed

        // LevelObjects.009
        GameObject* obj_10 = game->AddCubeToWorld(Vector3(-8.026712f, 0.0f, 0.2866457f), Vector3(1.334136f, 1.05f, 1.334136f), 0.0f);
        // No rotation needed

        // LevelObjects.010
        GameObject* obj_11 = game->AddCubeToWorld(Vector3(-7.7f, 0.0f, -3.5f), Vector3(1.919804f, 1.68f, 1.919804f), 0.0f);
        // No rotation needed

        // LevelObjects.011
        GameObject* obj_12 = game->AddCubeToWorld(Vector3(-8.4f, 0.0f, -14.0f), Vector3(0.8586729f, 0.7f, 0.8586729f), 0.0f);
        // No rotation needed

        // LevelObjects.012
        GameObject* obj_13 = game->AddCubeToWorld(Vector3(-18.2f, 0.0f, -2.1f), Vector3(1.423589f, 0.7f, 1.450221f), 0.0f);
        // No rotation needed

        // LevelObjects.013
        GameObject* obj_14 = game->AddCubeToWorld(Vector3(-18.2f, 0.0f, -4.9f), Vector3(1.423403f, 0.7f, 0.8932467f), 0.0f);
        // No rotation needed

        // LevelObjects.014
        GameObject* obj_15 = game->AddCubeToWorld(Vector3(44.1f, 0.0f, -4.2f), Vector3(1.419954f, 0.7f, 1.453151f), 0.0f);
        // No rotation needed

        // LevelObjects.015
        GameObject* obj_16 = game->AddCubeToWorld(Vector3(32.2f, 0.0f, 36.4f), Vector3(1.332991f, 1.170524f, 1.206722f), 0.0f);
        // No rotation needed

        // LevelObjects.016
        GameObject* obj_17 = game->AddCubeToWorld(Vector3(27.3f, 0.0f, -4.2f), Vector3(1.711547f, 1.170524f, 1.757765f), 0.0f);
        // No rotation needed

        // LevelObjects.017
        GameObject* obj_18 = game->AddCubeToWorld(Vector3(15.4f, 0.0f, -3.5f), Vector3(2.497697f, 1.638734f, 2.454285f), 0.0f);
        // No rotation needed

        // LevelObjects.018
        GameObject* obj_19 = game->AddCubeToWorld(Vector3(-1.4f, 0.0f, 32.9f), Vector3(1.332991f, 1.170524f, 1.206722f), 0.0f);
        // No rotation needed

        // LevelObjects.019
        GameObject* obj_20 = game->AddCubeToWorld(Vector3(11.9f, 0.0f, 11.2f), Vector3(3.146344f, 0.7f, 1.668168f), 0.0f);
        // No rotation needed

        // LevelObjects.020
        GameObject* obj_21 = game->AddCubeToWorld(Vector3(-11.9f, 0.0f, 12.6f), Vector3(2.268013f, 1.464633f, 2.835988f), 0.0f);
        // No rotation needed

        // LevelObjects.021
        GameObject* obj_22 = game->AddCubeToWorld(Vector3(32.9f, 0.0f, -4.2f), Vector3(1.4f, 4.025138f, 1.4f), 0.0f);
        // No rotation needed

        // LevelObjects.022
        GameObject* obj_23 = game->AddCubeToWorld(Vector3(-17.5f, 0.0f, 22.4f), Vector3(1.4f, 4.025138f, 1.4f), 0.0f);
        // No rotation needed

        // LevelObjects.023
        GameObject* obj_24 = game->AddCubeToWorld(Vector3(-10.5f, 0.0f, 34.3f), Vector3(1.423589f, 0.7f, 1.450221f), 0.0f);
        // No rotation needed

        // LevelObjects.024
        GameObject* obj_25 = game->AddCubeToWorld(Vector3(-10.5f, 0.0f, 31.5f), Vector3(1.423403f, 0.7f, 0.8932467f), 0.0f);
        // No rotation needed

        // LevelObjects.025
        GameObject* obj_26 = game->AddCubeToWorld(Vector3(17.65952f, -0.0508217f, 31.90392f), Vector3(0.8377652f, 0.7523248f, 1.412302f), 0.0f);
        // No rotation needed

        // LevelObjects.026
        GameObject* obj_27 = game->AddCubeToWorld(Vector3(15.94048f, 0.0508217f, 29.69608f), Vector3(1.520151f, 0.7315412f, 1.281573f), 0.0f);
        // No rotation needed

        // LevelWalls
        GameObject* obj_28 = game->AddCubeToWorld(Vector3(1.563296f, 0.0f, -16.10448f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.001
        GameObject* obj_29 = game->AddCubeToWorld(Vector3(-1.936704f, 0.0f, -16.10448f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.002
        GameObject* obj_30 = game->AddCubeToWorld(Vector3(-6.626704f, 0.0f, -16.10448f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.003
        GameObject* obj_31 = game->AddCubeToWorld(Vector3(6.323296f, 0.0f, -16.10448f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.004
        GameObject* obj_32 = game->AddCubeToWorld(Vector3(-11.3867f, 0.0f, -16.10448f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.005
        GameObject* obj_33 = game->AddCubeToWorld(Vector3(11.0133f, 0.0f, -16.10448f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.006
        GameObject* obj_34 = game->AddCubeToWorld(Vector3(11.0133f, 0.0f, -11.72689f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.007
        GameObject* obj_35 = game->AddCubeToWorld(Vector3(11.0133f, 0.0f, -7.036892f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.008
        GameObject* obj_36 = game->AddCubeToWorld(Vector3(15.31829f, 0.0f, -6.931891f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.009
        GameObject* obj_37 = game->AddCubeToWorld(Vector3(20.0083f, 0.0f, -6.931891f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.010
        GameObject* obj_38 = game->AddCubeToWorld(Vector3(24.4183f, 0.0f, -6.931891f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.011
        GameObject* obj_39 = game->AddCubeToWorld(Vector3(29.1083f, 0.0f, -6.931891f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.012
        GameObject* obj_40 = game->AddCubeToWorld(Vector3(33.51829f, 0.0f, -6.931891f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.013
        GameObject* obj_41 = game->AddCubeToWorld(Vector3(38.20829f, 0.0f, -6.931891f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.014
        GameObject* obj_42 = game->AddCubeToWorld(Vector3(-11.3867f, 0.0f, -11.76189f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.015
        GameObject* obj_43 = game->AddCubeToWorld(Vector3(-11.3867f, 0.0f, -7.001891f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.016
        GameObject* obj_44 = game->AddCubeToWorld(Vector3(-16.0067f, 0.0f, -6.931891f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.017
        GameObject* obj_45 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, -6.931891f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.018
        GameObject* obj_46 = game->AddCubeToWorld(Vector3(42.65329f, 0.0f, -6.931891f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.019
        GameObject* obj_47 = game->AddCubeToWorld(Vector3(47.3433f, 0.0f, -6.931891f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.020
        GameObject* obj_48 = game->AddCubeToWorld(Vector3(47.4133f, 0.0f, 1.713107f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.021
        GameObject* obj_49 = game->AddCubeToWorld(Vector3(47.4133f, 0.0f, 10.42811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.022
        GameObject* obj_50 = game->AddCubeToWorld(Vector3(47.4133f, 0.0f, 19.16061f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.023
        GameObject* obj_51 = game->AddCubeToWorld(Vector3(47.4133f, 0.0f, 27.87561f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.024
        GameObject* obj_52 = game->AddCubeToWorld(Vector3(47.4133f, 0.0f, 36.45061f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.025
        GameObject* obj_53 = game->AddCubeToWorld(Vector3(47.4133f, 0.0f, 45.16561f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.026
        GameObject* obj_54 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, 10.42811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.027
        GameObject* obj_55 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, 19.16061f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.028
        GameObject* obj_56 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, 27.87561f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.029
        GameObject* obj_57 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, 36.45061f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.030
        GameObject* obj_58 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, 45.16561f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.031
        GameObject* obj_59 = game->AddCubeToWorld(Vector3(-20.7667f, 0.0f, 1.783109f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.032
        GameObject* obj_60 = game->AddCubeToWorld(Vector3(12.6618f, 0.0f, 45.21811f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.033
        GameObject* obj_61 = game->AddCubeToWorld(Vector3(21.3943f, 0.0f, 45.21811f), Vector3(8.12f, 2.817597f, 0.4200012f), 0.0f);
        // No rotation needed

        // LevelWalls.034
        GameObject* obj_62 = game->AddCubeToWorld(Vector3(30.10929f, 0.0f, 45.21811f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.035
        GameObject* obj_63 = game->AddCubeToWorld(Vector3(38.6843f, 0.0f, 45.21811f), Vector3(8.12f, 2.817597f, 0.4200012f), 0.0f);
        // No rotation needed

        // LevelWalls.036
        GameObject* obj_64 = game->AddCubeToWorld(Vector3(4.016797f, 0.0f, 45.21811f), Vector3(8.12f, 2.817597f, 0.4200012f), 0.0f);
        // No rotation needed

        // LevelWalls.037
        GameObject* obj_65 = game->AddCubeToWorld(Vector3(-4.614203f, 0.0f, 45.21811f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.038
        GameObject* obj_66 = game->AddCubeToWorld(Vector3(-12.68171f, 0.0f, 45.21811f), Vector3(7.795199f, 2.817597f, 0.4200011f), 0.0f);
        // No rotation needed

        // LevelWalls.039
        GameObject* obj_67 = game->AddCubeToWorld(Vector3(11.0133f, 0.0f, -2.416891f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.040
        GameObject* obj_68 = game->AddCubeToWorld(Vector3(11.0133f, 0.0f, 2.273109f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.041
        GameObject* obj_69 = game->AddCubeToWorld(Vector3(-11.3867f, 0.0f, -2.45189f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.042
        GameObject* obj_70 = game->AddCubeToWorld(Vector3(-11.3867f, 0.0f, 2.308109f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.043
        GameObject* obj_71 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 2.518108f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.044
        GameObject* obj_72 = game->AddCubeToWorld(Vector3(-2.986704f, 0.0f, 2.518108f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.045
        GameObject* obj_73 = game->AddCubeToWorld(Vector3(-6.626704f, 0.0f, 2.518108f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.046
        GameObject* obj_74 = game->AddCubeToWorld(Vector3(6.323296f, 0.0f, 2.518108f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.047
        GameObject* obj_75 = game->AddCubeToWorld(Vector3(-0.1867039f, 0.0f, -16.10448f), Vector3(1.218f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.048
        GameObject* obj_76 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 6.823109f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.049
        GameObject* obj_77 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 11.51311f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.050
        GameObject* obj_78 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 15.92311f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.051
        GameObject* obj_79 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 20.61311f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.052
        GameObject* obj_80 = game->AddCubeToWorld(Vector3(-1.341705f, 0.0f, 20.71811f), Vector3(4.06f, 2.817597f, 0.4200006f), 0.0f);
        // No rotation needed

        // LevelWalls.053
        GameObject* obj_81 = game->AddCubeToWorld(Vector3(-6.031703f, 0.0f, 20.71811f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.054
        GameObject* obj_82 = game->AddCubeToWorld(Vector3(-16.8817f, 0.0f, 20.71811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.055
        GameObject* obj_83 = game->AddCubeToWorld(Vector3(-12.1917f, 0.0f, 20.71811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.056
        GameObject* obj_84 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 41.2631f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.057
        GameObject* obj_85 = game->AddCubeToWorld(Vector3(2.963296f, 0.0f, 36.57311f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.058
        GameObject* obj_86 = game->AddCubeToWorld(Vector3(-7.186704f, 0.0f, 32.16311f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.059
        GameObject* obj_87 = game->AddCubeToWorld(Vector3(-7.186704f, 0.0f, 27.47311f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.060
        GameObject* obj_88 = game->AddCubeToWorld(Vector3(-11.9817f, 0.0f, 36.46811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.061
        GameObject* obj_89 = game->AddCubeToWorld(Vector3(-7.291705f, 0.0f, 36.46811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.062
        GameObject* obj_90 = game->AddCubeToWorld(Vector3(7.268297f, 0.0f, 20.61311f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.063
        GameObject* obj_91 = game->AddCubeToWorld(Vector3(11.95829f, 0.0f, 20.61311f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.064
        GameObject* obj_92 = game->AddCubeToWorld(Vector3(7.268297f, 0.0f, 36.46811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.065
        GameObject* obj_93 = game->AddCubeToWorld(Vector3(11.95829f, 0.0f, 36.46811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.066
        GameObject* obj_94 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 31.77811f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.067
        GameObject* obj_95 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 36.46811f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.068
        GameObject* obj_96 = game->AddCubeToWorld(Vector3(15.12229f, 0.0f, 27.36811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.069
        GameObject* obj_97 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 27.36811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.070
        GameObject* obj_98 = game->AddCubeToWorld(Vector3(24.46729f, 0.0f, 27.36811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.071
        GameObject* obj_99 = game->AddCubeToWorld(Vector3(29.15729f, 0.0f, 27.36811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.072
        GameObject* obj_100 = game->AddCubeToWorld(Vector3(33.5673f, 0.0f, 27.36811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.073
        GameObject* obj_101 = game->AddCubeToWorld(Vector3(38.25729f, 0.0f, 27.36811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.074
        GameObject* obj_102 = game->AddCubeToWorld(Vector3(38.36229f, 0.0f, 31.77811f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.075
        GameObject* obj_103 = game->AddCubeToWorld(Vector3(38.36229f, 0.0f, 36.46811f), Vector3(0.7f, 4.025138f, 0.7f), 0.0f);
        // No rotation needed

        // LevelWalls.076
        GameObject* obj_104 = game->AddCubeToWorld(Vector3(29.1433f, 0.0f, 1.713107f), Vector3(0.4200006f, 2.817597f, 8.12f), 0.0f);
        // No rotation needed

        // LevelWalls.077
        GameObject* obj_105 = game->AddCubeToWorld(Vector3(29.1433f, 0.0f, 10.42811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.078
        GameObject* obj_106 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 22.92311f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.079
        GameObject* obj_107 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 18.51311f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.080
        GameObject* obj_108 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 14.17311f), Vector3(0.4200003f, 2.817597f, 4.06f), 0.0f);
        // No rotation needed

        // LevelWalls.081
        GameObject* obj_109 = game->AddCubeToWorld(Vector3(19.81229f, 0.0f, 9.763107f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // LevelWalls.082
        GameObject* obj_110 = game->AddCubeToWorld(Vector3(33.51829f, 0.0f, 10.42811f), Vector3(4.06f, 2.817597f, 0.42f), 0.0f);
        // No rotation needed

        // LevelWalls.083
        GameObject* obj_111 = game->AddCubeToWorld(Vector3(38.20829f, 0.0f, 10.42811f), Vector3(0.6999999f, 4.025138f, 0.6999999f), 0.0f);
        // No rotation needed

        // Platform
        GameObject* obj_112 = game->AddCubeToWorld(Vector3(-0.1867039f, 0.0f, -6.906935f), Vector3(1.75f, 0.35f, 1.75f), 0.0f);
        // No rotation needed

        // ProjectLevel
        GameObject* obj_113 = game->AddCubeToWorld(Vector3(0.0f, 0.0f, 0.0f), Vector3(0.5f, 0.5f, 0.5f), 0.0f);
        // No rotation needed

    }
}
