void dealer_list_prepare();
void garage_catalog_prepare();

void car_list_load_for_page(int page_id)
{
    int v1;
    int v2;
    int v3;

    switch (page_id) {
    case 0x35:
        v2 = 0x74;
        dealer_list_prepare(v2, 1);
        return;
    case 0x39:
        v2 = 0x6e;
        dealer_list_prepare(v2, 1);
        return;
    case 0x3d:
        v2 = 0x68;
        dealer_list_prepare(v2, 1);
        return;
    case 0x41:
        v2 = 0x73;
        dealer_list_prepare(v2, 1);
        return;
    case 0x45:
        v2 = 0x61;
        dealer_list_prepare(v2, 1);
        return;
    case 0x49:
        v2 = 0x6d;
        dealer_list_prepare(v2, 1);
        return;
    case 0x4d:
        v2 = 0x6c;
        dealer_list_prepare(v2, 1);
        return;
    case 0x51:
        v2 = 0x76;
        dealer_list_prepare(v2, 1);
        return;
    case 0x55:
        v2 = 0x64;
        dealer_list_prepare(v2, 1);
        return;
    case 0x59:
        v2 = 0x63;
        dealer_list_prepare(v2, 1);
        return;
    case 0x5a:
        v3 = 0x74;
        dealer_list_prepare(v3, 3);
        return;
    case 0x5b:
        v3 = 0x6e;
        dealer_list_prepare(v3, 3);
        return;
    case 0x5c:
        v3 = 0x68;
        dealer_list_prepare(v3, 3);
        return;
    case 0x5d:
        v3 = 0x73;
        dealer_list_prepare(v3, 3);
        return;
    case 0x5e:
        v3 = 0x61;
        dealer_list_prepare(v3, 3);
        return;
    case 0x5f:
        v3 = 0x6d;
        dealer_list_prepare(v3, 3);
        return;
    case 0x60:
        v3 = 0x6c;
        dealer_list_prepare(v3, 3);
        return;
    case 0x61:
        v3 = 0x76;
        dealer_list_prepare(v3, 3);
        return;
    case 0x62:
        v3 = 0x64;
        dealer_list_prepare(v3, 3);
        return;
    case 0x63:
        v3 = 0x63;
        dealer_list_prepare(v3, 3);
        return;
    case 0x6e:
        garage_catalog_prepare(0x67, 2);
    default:
        return;
    }
}
